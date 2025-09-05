#include <malloc.h>
#include <iostream>
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stddef.h>

#include <GL/gl.h>
#include <GL/glut.h>

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/opencv.hpp>

#include <onnxruntime_cxx_api.h>
#include <iostream>
#include <unistd.h>

extern "C"
{
#include <libavcodec/avcodec.h>
#include <libavdevice/avdevice.h>
#include <libavformat/avformat.h>
#include <libavutil/mathematics.h>
#include <libavutil/opt.h>
#include <libavutil/time.h>
#include <libavutil/timestamp.h>
#include <libswscale/swscale.h>
}

// Set '1' to choose a type of file to play
#define LOAD_RGB24   1
#define LOAD_BGR24   0
#define LOAD_BGRA    0
#define LOAD_YUV420P 0

int screen_w = 1920, screen_h = 1080;
const int pixel_w = 1920, pixel_h = 1080;

// Bit per Pixel
#if LOAD_BGRA
const int bpp = 32;
#elif LOAD_RGB24|LOAD_BGR24
const int bpp = 24;
#elif LOAD_YUV420P
const int bpp = 12;
#endif

// YUV file
FILE *fp = NULL;
unsigned char buffer[pixel_w * pixel_h * bpp / 8];
unsigned char buffer_convert[pixel_w * pixel_h * 3];

using namespace std;
using namespace cv;

Mat orgFrame;
Mat orgFrame_show;

VideoCapture m_cap;

int main(int argc, char* argv[])
{
    char *inUrl = "/usr/src/test.mp4";

    m_cap.open(inUrl);

    /// Initialize ONNX environment
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "YOLOv5");
    Ort::SessionOptions session_options;
    session_options.SetIntraOpNumThreads(1);
    session_options.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_EXTENDED);

    /// Model path
    const char* model_path = "yolov5s.onnx";
    if (access(model_path, F_OK) != 0)
    {
        std::cerr << "Model file does not exist: " << model_path << std::endl;
        return -1;
    }

    Ort::Session session(env, model_path, session_options);
    Ort::AllocatorWithDefaultOptions allocator;

    Ort::AllocatedStringPtr input_name_ptr = session.GetInputNameAllocated(0, allocator);
    const char* input_name = input_name_ptr.get();
    std::vector<const char*> input_names{input_name};

    Ort::TypeInfo input_type_info = session.GetInputTypeInfo(0);
    auto tensor_info = input_type_info.GetTensorTypeAndShapeInfo();
    std::vector<int64_t> input_dims = tensor_info.GetShape();

    for (auto& dim : input_dims)
    {
        if (dim < 0) dim = 640; /// Replace dynamic dimensions
    }

    int input_height = input_dims[2];
    int input_width = input_dims[3];

    Ort::AllocatedStringPtr output_name_ptr = session.GetOutputNameAllocated(0, allocator);
    const char* output_name = output_name_ptr.get();
    std::vector<const char*> output_names{output_name};

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB );
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(screen_w, screen_h);
    glutCreateWindow("Simplest Video Play OpenGL");

    while(1)
    {
        if (!m_cap.grab())
        {
            continue;
        }

        if (!m_cap.retrieve(orgFrame))
        {
            continue;
        }

        /// Image preprocessing
        cv::Mat resized_img;
        cv::resize(orgFrame, resized_img, cv::Size(input_width, input_height));
        resized_img.convertTo(resized_img, CV_32F, 1.0 / 255.0);

        std::vector<float> input_tensor_values(input_dims[1] * input_height * input_width);
        std::vector<cv::Mat> chw(3);
        for (int i = 0; i < 3; ++i)
        {
            chw[i] = cv::Mat(input_height, input_width, CV_32F, input_tensor_values.data() + i * input_height * input_width);
        }
        cv::split(resized_img, chw);

        Ort::MemoryInfo memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
        Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
                                      memory_info,
                                      input_tensor_values.data(),
                                      input_tensor_values.size(),
                                      input_dims.data(),
                                      input_dims.size());

        auto output_tensors = session.Run(Ort::RunOptions{nullptr},
                                          input_names.data(), &input_tensor, 1,
                                          output_names.data(), 1);

        float* output_data = output_tensors[0].GetTensorMutableData<float>();
        auto output_shape = output_tensors[0].GetTensorTypeAndShapeInfo().GetShape();

        int num_boxes = output_shape[1];
        int num_classes = output_shape[2] - 5;

        for (int i = 0; i < num_boxes; ++i)
        {
            float conf = output_data[i * (num_classes + 5) + 4];
            if (conf > 0.4f)
            {
                float x = output_data[i * (num_classes + 5) + 0];
                float y = output_data[i * (num_classes + 5) + 1];
                float w = output_data[i * (num_classes + 5) + 2];
                float h = output_data[i * (num_classes + 5) + 3];

                int x0 = static_cast<int>((x - w / 2) * orgFrame.cols / input_width);
                int y0 = static_cast<int>((y - h / 2) * orgFrame.rows / input_height);
                int x1 = static_cast<int>((x + w / 2) * orgFrame.cols / input_width);
                int y1 = static_cast<int>((y + h / 2) * orgFrame.rows / input_height);

                cv::rectangle(orgFrame, cv::Point(x0, y0), cv::Point(x1, y1), cv::Scalar(0, 255, 0), 2);
            }
        }

        cvtColor(orgFrame, orgFrame_show, COLOR_BGR2RGB);

        glRasterPos3f(-1.0f, 1.0f, 0);
        glPixelZoom((float)screen_w / (float)pixel_w, -(float)screen_h / pixel_h);

        glDrawPixels(orgFrame_show.cols, orgFrame_show.rows, GL_RGB, GL_UNSIGNED_BYTE, orgFrame_show.data);

        glutSwapBuffers();
    }

    return 0;
}
