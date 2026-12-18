# Homemade PE Parser in C++

An educational project for understanding the PE format.

## How to run

Run the `make` command. It will generate a `build` folder at the root of the project, containing the `main` binary.

You can try parsing an example with this command:

`./build/main tests/dataset/helloworld.exe`

You can also clean up the `build` folder with `make clean`.

## PE Format

<img src="./assets/img/PE_format_scheme.png" alt="PE Format scheme" width="67%"/>