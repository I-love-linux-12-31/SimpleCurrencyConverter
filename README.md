# SimpleCurrencyConverter
Simple currency converter app wrttiten in C with Russia Central Bank API

![Screenshot](https://github.com/I-love-linux-12-31/SimpleCurrencyConverter/blob/main/demo_image.png)

## Dependencies 

* libadwaita
* libcurl
* libxml2

### Build dependencies 
**Ubuntu/Debian:**
```bash
sudo apt install libadwaita-1-dev libcurl4-openssl-dev libxml2-dev cmake build-essential
```

**Fedora:**
```bash
sudo dnf install libadwaita-devel libcurl-devel libxml2-devel cmake gcc
```

## How to build

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

## License: GPLv3

