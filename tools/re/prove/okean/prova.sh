#!/bin/bash
# compila il generatore, scrive lo sfondo e lo mostra ingrandito
set -e
R=/media/randolph/Data/Claude/melchior-688; S=/tmp/claude-1000/s/857147928380/scratchpad/ok; B=$R/engine/build-principale
g++ -O2 -std=c++20 -Wall -Wextra -Wshadow -DM688_DATI="\"$R/data/motore\"" -I$R/engine/app -I$R/engine/grafica/include -I$R/engine/nucleo/include $R/engine/strumenti/consolle_sonar_alfa.cpp -L$B -lgrafica -lnucleo -lpthread -o $S/gen
$S/gen --prova $S
$R/tools/venv/bin/python -I - $S <<'P'
import struct,sys
from PIL import Image
S=sys.argv[1]; d=open(S+'/sonar_alfa_moderno.con','rb').read()
w,h,p,n=struct.unpack_from('<4H',d,4); o=12
pal=[(0,0,0)]*256
for i in range(n): pal[p+i]=tuple(d[o+3*i:o+3*i+3])
o+=3*n+2; l=d[o]; o+=1+l+8
im=Image.new('P',(w,h)); im.putpalette(sum(map(list,pal),[])); im.putdata(d[o:o+w*h]); im.convert('RGB').resize((w*2,h*2),0).save(S+'/sfondo.png')
P
