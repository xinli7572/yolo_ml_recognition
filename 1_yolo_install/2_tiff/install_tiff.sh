
#!/bin/sh



cd /usr/src/yolo5_install/install/2_tiff/
tar xvf  libffi-3.4.5.tar.gz -C /usr/src/yolo5_install/installer
cd /usr/src/yolo5_install/installer/libffi-3.4.5
./configure --prefix=/usr/src/so/tiff/

make
make install


