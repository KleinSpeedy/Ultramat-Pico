# Ultramat-Pico

Implementation for Pi-Pico microcontroller for the Ultramat project.

### Development

Project needs `protoc` compiler as pip package.
Scripts need `pyserial` as pip package.

```sh
python3 -m venv .venv
. .venv/bin/activate
pip3 install pyserial protobuf
```

```sh
cmake -S . -B build
cmake --build build
```
