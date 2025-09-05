
#!/bin/sh


cd /usr/src/yolo5_install/install/6_pip_torch/
#wget  https://bootstrap.pypa.io/get-pip.py --no-check-certificate
python3 get-pip.py
#pip uninstall torch -y
#pip cache purge
pip install torch torchvision torchaudio --root-user-action=ignore
