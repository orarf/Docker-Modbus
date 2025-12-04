# ModbusLib Example Project

This repository contains a Modbus client example based on the local `ModbusLib` library.

Quick build (Linux):

```sh
mkdir -p build
cd build
cmake ..
make
```

The executable will be in `build/main`.

Notes:
- The project includes a copy of `ModbusLib` under `ModbusLib/` and a local Modbus build under `ModbusLib/cmake_build_linux_release/`.
- Remove or exclude large build directories if you plan to push to a remote repository.

To push to GitHub (example):

```sh
# create repo on GitHub and then:
git remote add origin https://github.com/<youruser>/<repo>.git
git push -u origin main
```
