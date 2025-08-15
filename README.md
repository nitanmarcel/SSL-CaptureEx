# SSL Traffic Capture Tool

Simple example of capturing SSL traffic by hooking `SSL_read` and `SSL_write` functions and parsing with Boost Beast.

## Requirements

- Linux
- CMake
- Clang compiler
- OpenSSL development libraries

## Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
make
```

## Usage

```bash
./ssl_capture
```
