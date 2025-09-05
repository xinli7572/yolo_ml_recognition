# 🚗 Embedded Vehicle Detection System  
*YOLOv5 + ONNX Runtime + OpenCV + OpenGL (C/C++)*


https://github.com/user-attachments/assets/58733779-48c5-4900-a6ff-24dc1a82594c


This project implements a real-time vehicle detection system optimized for embedded platforms. It uses the **YOLOv5** model (converted to ONNX format) for CNN-based object detection, with **ONNX Runtime** for inference in a pure C/C++ environment. The system reads **RTMP video streams** via **OpenCV**, and visualizes detection results using **OpenGL**.

---

## 🚀 Features

- 🧠 **CNN-based object detection** using YOLOv5 (ONNX)
- ⚙️ **ONNX Runtime inference** in C/C++ (no Python dependencies)
- 📡 **RTMP video stream input** using OpenCV
- 🎥 **Real-time visualization** with OpenGL
- 💻 **Embedded-friendly** design for low-power devices (ARM, Jetson, etc.)

---

## 📷 System Architecture
```
[RTMP Camera Stream]
↓
[OpenCV: Decode & Preprocess Frames]
↓
[ONNX Runtime: Run YOLOv5s.onnx]
↓
[OpenGL: Render Detection Results]
↓
[Display with Bounding Boxes & Labels]
```

---

## 📦 Dependencies

Make sure the following are installed:

- C++17 or later
- [ONNX Runtime (C/C++)](https://github.com/microsoft/onnxruntime)
- [OpenCV 4.x](https://opencv.org/)
- [OpenGL](https://www.opengl.org/) (with GLFW / GLUT)

---

## ⚙️ Build & Run

### 1. Clone the repository

```bash
git clone https://github.com/xinli7572/yolo_ml_recognition.git
cd yolo_ml_recognition
```

### 2. Build the project
```
mkdir build && cd build
cmake ..
make
```

### 3. Run the application
```
./vehicle_detector rtmp://your-stream-url/live
```


Replace your-stream-url with your actual RTMP stream address.

## 🗂️ Project Structure
```
yolo_ml_recognition/
├── models/
│   └── yolov5s.onnx           # YOLOv5 ONNX model
├── src/
│   ├── main.cpp               # Entry point
│   ├── inference.cpp          # ONNX Runtime inference logic
│   ├── video_stream.cpp       # RTMP handling with OpenCV
│   └── render.cpp             # OpenGL-based visualization
├── include/                   # Header files
├── CMakeLists.txt             # CMake configuration
└── README.md                  # Project documentation
```

## 🔧 Roadmap

 Add support for other object types (e.g., pedestrians, signs)

 Benchmark performance (FPS, latency) on various hardware

 Add support for USB webcam and local video input

 Improve GUI with overlays and real-time stats

## 📄 License

This project is released under the MIT License
.

## 🙌 Contributing

Contributions are welcome! Please open an issue or submit a pull request to help improve this project.




















