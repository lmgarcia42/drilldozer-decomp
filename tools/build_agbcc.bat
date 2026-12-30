@echo off
setlocal
set PATH=C:\devkitPro\msys2\usr\bin;C:\devkitPro\devkitARM\bin;%PATH%
if not exist tools\agbcc (
    git clone --depth 1 https://github.com/pret/agbcc.git tools\agbcc
)
C:\devkitPro\msys2\usr\bin\bash.exe -c "cd tools/agbcc && make -C gcc s-genrtl s-peep s-opinit s-recog s-extract s-output s-emit s-flags s-codes s-config s-attr s-attrtab s-check -j1 CFLAGS='-O2 -std=gnu99 -Wno-error -Wno-implicit-int -Wno-implicit-function-declaration -Wno-incompatible-pointer-types -Wno-int-conversion -Wno-return-mismatch' && make -C gcc -j8 CFLAGS='-O2 -std=gnu99 -Wno-error -Wno-implicit-int -Wno-implicit-function-declaration -Wno-incompatible-pointer-types -Wno-int-conversion -Wno-return-mismatch' && cp gcc/agbcc.exe ../agbcc.exe"
if errorlevel 1 exit /b 1
echo Built tools\agbcc.exe successfully!
