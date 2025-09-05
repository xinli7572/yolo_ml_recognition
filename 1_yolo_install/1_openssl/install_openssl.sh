
#!/bin/sh


cd /usr/src/yolo5_install/install/1_openssl/
tar xvf openssl-1.1.1l.tar.gz  -C /usr/src/yolo5_install/installer
cd /usr/src/yolo5_install/installer/openssl-1.1.1l
./config --prefix=/usr/src/so/ssl/

make
make install


