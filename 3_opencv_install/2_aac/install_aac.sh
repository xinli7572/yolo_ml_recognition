#!/bin/sh

path=$PWD


tar xvf fdk-aac-2.0.1.tar.gz -C /usr/src/debian_install/installer
cd /usr/src/debian_install/installer/fdk-aac-2.0.1

./configure --prefix=/usr/src/so/

make
make install


