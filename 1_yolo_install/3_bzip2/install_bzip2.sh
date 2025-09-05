
#!/bin/sh



cd /usr/src/yolo5_install/install/3_bzip2/
#wget https://www.sourceware.org/pub/bzip2/bzip2-1.0.8.tar.gz --no-check-certificate
tar xvf  bzip2-1.0.8.tar.gz -C /usr/src/yolo5_install/installer
cd /usr/src/yolo5_install/installer/bzip2-1.0.8

make CFLAGS="-fPIC"
make install
