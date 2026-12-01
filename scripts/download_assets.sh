#!/bin/bash

set -xe

mkdir -p assets
wget https://ota.ox.ac.uk/llds/xmlui/bitstream/handle/20.500.14106/2474/2474.zip?sequence=4&isAllowed=y -O assets/lcmc.zip
unzip assets/lcmc.zip -d assets/lcmc
mkdir -p assets/makemeahanzi && wget https://raw.githubusercontent.com/skishore/makemeahanzi/refs/heads/master/dictionary.txt -O assets/makemeahanzi/dictionary.txt
