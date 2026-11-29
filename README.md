# selfMadeOS
勉強用

## 設計方針

1. Linuxなど既存OSのカーネルコードに依存しない。<br>
2. UEFIから独自カーネルを起動する。<br>
3. カーネルはC++を主体として実装する。<br>
4. ハードウェア依存処理はx86_64用のコードに分離する。<br>
5. カーネル内部の各機能はモジュール化する。<br>
6. 最初はシングルCPU・シングルコアを前提に実装する。<br>
7. 仮想マシン上で動作確認してから実機対応を進める。<br>
8. GUIは実装せず、CUIを中心とする。<br>

## DevEnvパッケージ
```
sudo pacman -S --needed \
    base-devel \
    git \
    python \
    nasm \
    acpica \
    gdb \
    qemu-system-x86 \
    edk2-ovmf \
    dosfstools \
    mtools \
    xorriso \
    gptfdisk \
    elfutils
```

## ディレクトリつりー（予想図）
```
selfMadeOS/
├── boot/
│   └── loader/
├── kernel/
│   ├── arch/
│   │   └── x86_64/
│   ├── mm/
│   ├── drivers/
│   ├── lib/
│   └── main.cpp
├── include/
│   └── myos/
├── userland/
├── scripts/
├── build/
├── Makefile
└── README.md
```
`build/`はビルドしたもの専用

## edk2について

リポジトリを落としたら
`git submodule update --init --recursive`

その後
`make -c BaseTools`

その後edk2の中の
`edksetup.sh`
をsource

## qemuでuefi実行

```
qemu-system-x86_64 \
    -machine q35 \
    -m 1024 \
    -drive if=pflash,format=raw,readonly=on,file=/usr/share/edk2/x64/OVMF_CODE.4m.fd \
    -drive if=pflash,format=raw,file=OVMF_VARS.fd
```