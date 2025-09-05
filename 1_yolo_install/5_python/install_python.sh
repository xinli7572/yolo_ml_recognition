
#!/bin/sh

sudo apt update
sudo apt install -y build-essential
sudo apt install zlib1g-dev
sudo apt install libffi-dev libssl-dev libbz2-dev libreadline-dev libsqlite3-dev libncursesw5-dev xz-utils tk-dev uuid-dev liblzma-dev

export PATH=/usr/src/so/ssl/bin:$PATH
export LD_LIBRARY_PATH=/usr/src/so/ssl/lib:$LD_LIBRARY_PATH
export CFLAGS="-I/usr/src/so/ssl/include"
export LDFLAGS="-L/usr/src/so/ssl/lib"

export PATH=/usr/src/so/tiff/bin:$PATH
export LD_LIBRARY_PATH=/usr/src/so/tiff/lib:$LD_LIBRARY_PATH
export CFLAGS="-I/usr/src/so/tiff/include"
export LDFLAGS="-L/usr/src/so/tiff/lib"
export PKG_CONFIG_PATH="/usr/src/so/tiff/lib/pkgconfig"


cd /usr/src/yolo5_install/install/5_python/
#wget https://www.python.org/ftp/python/3.10.16/Python-3.10.16.tgz --no-check-certificate
tar xvf Python-3.10.16.tgz -C /usr/src/yolo5_install/installer
cd  /usr/src/yolo5_install/installer/Python-3.10.16

./configure --with-ensurepip=upgrade --enable-optimizations --with-openssl=/usr/src/so/ssl --with-system-ffi=/usr/src/so/tiff

make
make install


