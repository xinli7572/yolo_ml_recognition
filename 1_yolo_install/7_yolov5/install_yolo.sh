
#!/bin/sh


export PATH=/usr/src/so/ssl/bin:$PATH
export LD_LIBRARY_PATH=/usr/src/so/ssl/lib:$LD_LIBRARY_PATH
export CFLAGS="-I/usr/src/so/ssl/include"
export LDFLAGS="-L/usr/src/so/ssl/lib"

export PATH=/usr/src/so/tiff/bin:$PATH
export LD_LIBRARY_PATH=/usr/src/so/tiff/lib:$LD_LIBRARY_PATH
export CFLAGS="-I/usr/src/so/tiff/include"
export LDFLAGS="-L/usr/src/so/tiff/lib"
export PKG_CONFIG_PATH="/usr/src/so/tiff/lib/pkgconfig"


cd /usr/src/yolo5_install/install/7_yolov5/
#apt-get install git
#git clone https://github.com/ultralytics/yolov5.git
tar xvf yolov5.tar -C /usr/src/
cd /usr/src/yolov5
pip install -U -r requirements.txt --root-user-action=ignore



#python3 detect.py --source /usr/src/test/test.jpg
#================================================

#pip install torch torchvision torchaudio cudatoolkit=11.3 -f https://download.pytorch.org/whl/torch_stable.html

#================================================
