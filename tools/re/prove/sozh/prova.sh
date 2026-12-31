#!/bin/bash
# compila il generatore del Sozh, scrive lo sfondo e lo mostra ingrandito, col carrello al centro:   prova.sh <cartella>
set -e
R=$(cd "$(dirname "$0")/../../../.." && pwd); S=$1; B=$R/engine/build-principale; mkdir -p "$S"
g++ -O2 -std=c++20 -Wall -Wextra -Wshadow -DM688_DATI="\"$R/data/motore\"" -I"$R/engine/app" -I"$R/engine/grafica/include" -I"$R/engine/nucleo/include" "$R/engine/strumenti/consolle_carta_alfa.cpp" -L"$B" -lgrafica -lnucleo -lpthread -o "$S/gen"
"$S/gen" --prova "$S"
"$R/tools/venv/bin/python" -I - "$S" <<'P'
import struct,sys
from PIL import Image
S=sys.argv[1]; d=open(S+'/carta_alfa.con','rb').read()
w,h,p,n=struct.unpack_from('<4H',d,4); o=12
pal=[(0,0,0)]*256
for i in range(n): pal[p+i]=tuple(d[o+3*i:o+3*i+3])
o+=3*n; q=struct.unpack_from('<H',d,o)[0]; o+=2
im=Image.new('RGB',(w,h))
for _ in range(q):
    l=d[o]; nome=d[o+1:o+1+l]; o+=1+l; x,y,a,b=struct.unpack_from('<4H',d,o); o+=8
    px=im.load()
    for i in range(a*b):
        if d[o+i]: px[x+i%a,y+i//a]=pal[d[o+i]]
    o+=a*b
    if nome==b'sfondo': im.paste((150,200,214),(254,50,942,442))
im.resize((w*2,h*2),0).save(S+'/sfondo.png')
P
