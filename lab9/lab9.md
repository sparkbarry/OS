# Lab 9

Chengwen Yang

## Part A

![alt](./IMG_2355.jpeg)

## Part B

![alt](./1.png)

## Part C

![alt](./2.png)

1. Producer `0xefa70bf2e008`, consumer `0xff48376fa008` (run with `7 2.5`).

2. Logical (virtual) address.

3. Producer `0xc9ead52b0010`, consumer `0xc688d41b0010`.

4. `0x20010` in both programs, in the `.data` section.

5. No. `0x20010` is only an offset. The kernel loads it at a random base address, and the running address is base + `0x20010`.

6. Producer `0xc40`, consumer `0xbc0`. This is `_start`, not `main`.
