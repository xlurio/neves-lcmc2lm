# neves LCMC-to-LM

This codebase contains the program to develop the chinese language model the Lancaster Corpus of Mandarin Chinese (LCMC) to find statistics of the language usage in generic-domain.

# Build locally

```bash
mkdir -p assets
wget https://ota.ox.ac.uk/llds/xmlui/bitstream/handle/20.500.14106/2474/2474.zip?sequence=4&isAllowed=y -O assets/lcmc.zip
unzip assets/lcmc.zip -d assets/lcmc
mkdir -p assets/makemeahanzi && wget https://raw.githubusercontent.com/skishore/makemeahanzi/refs/heads/master/dictionary.txt -O assets/makemeahanzi/dictionary.txt
conan profile detect --force
conan install . --output-folder=build --build=missing
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build .
```
