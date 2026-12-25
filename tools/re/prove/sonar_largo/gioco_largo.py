"""La finestra vera del gioco con una tela a 960x540: clic, rotella, trascinamenti e fotografie, per le prove delle postazioni
larghe (sonar_largo, carta_larga). Tutto va alla sola finestra del gioco, mai al puntatore dell'utente (museo/guida.py)."""
import os
import sys
import time

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "museo"))
from guida import ButtonPress, ButtonPressMask, ButtonRelease, ButtonReleaseMask, Gioco, MotionNotify, PointerMotionMask  # noqa: E402

LARGO, ALTO = 960, 540


class GiocoLargo(Gioco):
    def misura(self):
        s = min(self.lw / LARGO, self.lh / ALTO)
        return s, (self.lw - LARGO * s) / 2, (self.lh - ALTO * s) / 2

    def punto(self, x, y):
        s, ox, oy = self.misura()
        return int(ox + (x + 0.5) * s), int(oy + (y + 0.5) * s)

    def premi(self, x, y, dopo=0.6):
        fx, fy = self.punto(x, y)
        self._manda(MotionNotify, PointerMotionMask, fx, fy)
        time.sleep(0.05)
        self._manda(ButtonPress, ButtonPressMask, fx, fy)
        time.sleep(0.12)
        self._manda(ButtonRelease, ButtonReleaseMask, fx, fy, stato=256)
        time.sleep(dopo)

    def rotella(self, x, y, su, scatti=1, dopo=0.6):
        fx, fy = self.punto(x, y)
        self._manda(MotionNotify, PointerMotionMask, fx, fy)
        for _ in range(scatti):
            self._manda(ButtonPress, ButtonPressMask, fx, fy, tasto=4 if su else 5)
            self._manda(ButtonRelease, ButtonReleaseMask, fx, fy, tasto=4 if su else 5)
            time.sleep(0.08)
        time.sleep(dopo)

    def trascina(self, x, y, dx, dy, passi=12, dopo=0.6):
        fx, fy = self.punto(x, y)
        self._manda(MotionNotify, PointerMotionMask, fx, fy)
        time.sleep(0.05)
        self._manda(ButtonPress, ButtonPressMask, fx, fy)
        for i in range(1, passi + 1):
            px, py = self.punto(x + dx * i / passi, y + dy * i / passi)
            time.sleep(0.05)
            self._manda(MotionNotify, PointerMotionMask, px, py, stato=256)
        time.sleep(0.05)
        self._manda(ButtonRelease, ButtonReleaseMask, px, py, stato=256)
        time.sleep(dopo)

    def foto(self):
        for _ in range(60):
            rgb = self._leggi()
            if rgb is not None:
                break
            time.sleep(0.5)
            self.rifinestra()
        return Image.fromarray(rgb.copy())

    def larga(self, im=None):
        """La tela larga riportata a 960x540"""
        s, ox, oy = self.misura()
        im = im or self.foto()
        return im.crop((int(ox), int(oy), int(ox + LARGO * s), int(oy + ALTO * s))).resize((LARGO, ALTO), Image.NEAREST)

    def e_larga(self, im):
        """In una finestra 4:3 la tela larga lascia due fasce nere sopra e sotto"""
        _, _, oy = self.misura()
        a = np.asarray(im)
        return oy > 8 and int(a[: int(oy) - 2].max()) == 0 and int(a[int(oy) + 4:int(oy) + 40].max()) > 40


def diff(a, b, zona):
    x, y, w, h = zona
    a, b = (np.asarray(i, dtype=int)[y:y + h, x:x + w] for i in (a, b))
    return float((np.abs(a - b).max(axis=2) > 24).mean() * 100)
