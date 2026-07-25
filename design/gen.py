#!/usr/bin/env python

#------------------------------------------------------------------------------
U  = 19.05
SP = 0.5

STAB_2U    = 24.0
STAB_SPACE = 100.0

#FOR_PCB = True
FOR_PCB = False

#------------------------------------------------------------------------------
class Layout:
  #----------------------------------------------------------------------------
  def __init__(self, w=0, h=0):
    self.x = 0
    self.y = 0
    self.w = w
    self.h = h
    self.keys = []
    self.holes = []
    self.holes_abs = []
    self.rects = []
    self.inv = False

  #----------------------------------------------------------------------------
  def space(self, size):
    self.x += size

  #----------------------------------------------------------------------------
  def row(self):
    self.x = 0
    self.y += 1.0
    self.h = max(self.h, self.y)

  #----------------------------------------------------------------------------
  def key(self, text, size=1.0, stab=None):
    self.keys += [(text, self.x + size/2, self.y + 0.5, size, stab)]
    self.x += size
    self.w = max(self.w, self.x)

  #----------------------------------------------------------------------------
  def hole(self, x, y, d):
    self.holes += [(x, y, d)]

  #----------------------------------------------------------------------------
  def hole_abs(self, x, y, d):
    self.circles += [(x, y, d)]

  #----------------------------------------------------------------------------
  def rect(self, x, y, w, h):
    self.rects += [(x, y, w, h)]

  #----------------------------------------------------------------------------
  def invert(self, inv):
    self.inv = inv

  #----------------------------------------------------------------------------
  def abs(self, x, y):
    self.x = x
    self.y = y

  #----------------------------------------------------------------------------
  def move(self, x, y):
    self.x += x

    if self.inv:
      self.y -= y
    else:
      self.y += y

  #----------------------------------------------------------------------------
  def line(self, x, y):
    xx = self.x
    yy = self.y
    self.move(x, y)
    self.lines += [(xx, yy, self.x, self.y)]

  #----------------------------------------------------------------------------
  def circle(self, d):
    self.circles += [(self.x, self.y, d)]

  #----------------------------------------------------------------------------
  def gen_plate(self, edge=0.0):
    w, h = self.w*U + edge*2, self.h*U + edge*2
    print('Layout size = (%.6f, %.6f)' % (w, h))

    self.ox, self.oy = w/2, h/2

    self.lines = []
    self.circles = []

    self.abs(0, 0)
    self.line(w, 0)
    self.line(0, h)
    self.line(-w, 0)
    self.line(0, -h)

    for text, x, y, size, stab in self.keys:
      self.abs(x*U + edge, y*U + edge)

      R = 14.0
      W = 6.0
      H = 12.6
      G = 1.7
      O = 0.6

      if stab is None:
        self.move(-R/2, -R/2)
        self.line(R, 0)
        self.line(0, R)
        self.line(-R, 0)
        self.line(0, -R)

        if FOR_PCB:
          self.abs(x*U + edge, y*U + edge)
          self.line(2, 0)

      else:
        self.invert(text == 'Space')

        self.move(-R/2, -R/2)
        self.line(R, 0)

        Rs = (R-G)/2 # Hole side
        Gl = (stab-R-W)/2 # Service gap length
        St = (H-G)/2 - O # Top side
        Sb = (H-G)/2 + O # Bottom side
        N  = (W-G)/2

        self.line(0, Rs)
        self.line(Gl, 0)
        self.line(0, -St)
        self.line(W, 0)
        self.line(0, H)
        self.line(-N, 0)
        self.line(0, G)
        self.line(-G, 0)
        self.line(0, -G)
        self.line(-N, 0)
        self.line(0, -Sb)
        self.line(-Gl, 0)
        self.line(0, Rs)
        self.line(-R, 0)
        self.line(0, -Rs)
        self.line(-Gl, 0)
        self.line(0, Sb)
        self.line(-N, 0)
        self.line(0, G)
        self.line(-G, 0)
        self.line(0, -G)
        self.line(-N, 0)
        self.line(0, -H)
        self.line(W, 0)
        self.line(0, St)
        self.line(Gl, 0)
        self.line(0, -Rs)

        if FOR_PCB:
          self.abs(x*U + edge, y*U + edge)
          self.line(2, 0)

        self.invert(False)

    for x, y, d in self.holes:
      self.abs(x*U + edge, y*U + edge)
      self.circle(d)

    for x, y, w, h in self.rects:
      self.abs(x*U + edge, y*U + edge)
      w, h = w*U, h*U
      self.move(-w/2, -h/2)
      self.line(w, 0)
      self.line(0, h)
      self.line(-w, 0)
      self.line(0, -h)

  #----------------------------------------------------------------------------
  def svg(self):
    svg  = ['<?xml version="1.0" standalone="no"?>']
    svg += ['<svg version="1.1" xmlns="http://www.w3.org/2000/svg">']

    for x0, y0, x1, y1 in self.lines:
      svg += ['<line x1="%.6fmm" y1="%.6fmm" x2="%.6fmm" y2="%.6fmm" stroke="black" stroke-width="1"/>' % (x0, y0, x1, y1)]

    for x, y, d in self.circles:
      svg += ['<circle cx="%.6fmm" cy="%.6fmm" r="%.6fmm" stroke="black" fill="transparent" stroke-width="1"/>' % (x, y, d/2)]

    svg += ['</svg>']

    return '\n'.join(svg)

  #----------------------------------------------------------------------------
  def dxf(self, layer=0):
    dxf = ['0', 'SECTION', '2', 'ENTITIES']

    for x0, y0, x1, y1 in self.lines:
      dxf += ['0', 'LINE', '8', str(layer)]
      dxf += ['10', '%.6f' % (x0-self.ox), '20', '%.6f' % -(y0-self.oy), '30', '0.0']
      dxf += ['11', '%.6f' % (x1-self.ox), '21', '%.6f' % -(y1-self.oy), '31', '0.0']

    for x, y, d in self.circles:
      dxf += ['0', 'CIRCLE', '8', str(layer)]
      dxf += ['10', '%.6f' % (x-self.ox), '20', '%.6f' % -(y-self.oy), '30', '0.0', '40', '%.6f' % (d/2)]

    dxf += ['0', 'ENDSEC', '0', 'EOF']

    return '\n'.join(dxf)


#------------------------------------------------------------------------------
l = Layout()

l.key('Esc')
l.key('F1')
l.key('F2')
l.key('F3')
l.key('F4')
l.key('F5')
l.key('F6')
l.key('F7')
l.key('F8')
l.key('F9')
l.key('F10')
l.key('F11')
l.key('F12')
l.key('Fn1')
l.key('Fn2')
l.space(SP)
l.key('PrtScr')
l.key('ScrollLock')
l.key('Pause')
l.row()

l.key('`')
l.key('1')
l.key('2')
l.key('3')
l.key('4')
l.key('5')
l.key('6')
l.key('7')
l.key('8')
l.key('9')
l.key('0')
l.key('-')
l.key('+')
l.key('Backspace', 2.0, STAB_2U)
l.space(SP)
l.key('Insert')
l.key('Home')
l.key('PgUp')
l.row()

l.key('Tab', 1.5)
l.key('Q')
l.key('W')
l.key('E')
l.key('R')
l.key('T')
l.key('Y')
l.key('U')
l.key('I')
l.key('O')
l.key('P')
l.key('{')
l.key('}')
l.key('|', 1.5)
l.space(SP)
l.key('Delete')
l.key('End')
l.key('PgDn')
l.row()

l.key("CapsLock", 1.75)
l.key('A')
l.key('S')
l.key('D')
l.key('F')
l.key('G')
l.key('H')
l.key('J')
l.key('K')
l.key('L')
l.key(':')
l.key('"')
l.key('Enter', 2.25, STAB_2U)
l.row()

l.key('Shift', 2.25, STAB_2U)
l.key('Z')
l.key('X')
l.key('C')
l.key('V')
l.key('B')
l.key('N')
l.key('M')
l.key('<')
l.key('>')
l.key('?')
l.key('Shift', 2.75, STAB_2U)
l.space(SP + 1.0)
l.key('Up')
l.row()

l.key('Ctrl', 1.25)
l.key('Win', 1.25)
l.key('Alt', 1.25)
l.key('Space', 6.25, STAB_SPACE)
l.key('Alt', 1.25)
l.key('Fn', 1.25)
l.key('Menu', 1.25)
l.key('Ctrl', 1.25)
l.space(SP)
l.key('Left')
l.key('Down')
l.key('Right')
l.row()

EDGE = 1.0

def add_holes(l, top=True):
  HD = 2.5

  l.hole(1.0, 1, HD)
  l.hole(5.0, 1, HD)
  l.hole(9.0, 1, HD)
  l.hole(13.0, 1, HD)
  l.hole(17.5, 1, HD)

  l.hole(2.5, 3, HD)
  l.hole(6.5, 3, HD)
  l.hole(10.5, 3, HD)
  l.hole(14.0, 3, HD)

  l.hole(1.0, 5, HD)
  l.hole(3.5, 5, HD)
  l.hole(10.25, 5, HD)
  l.hole(13.5, 5, HD)
  l.hole(17.5, 5, HD)

  if top:
    # Finger rest mount
    l.hole(15.25, 1, HD)
    l.hole(15.25, 5, HD)
    l.hole(16.0, 4, HD)
    l.hole(18.0, 4, HD)
    l.hole(15.25, 3, HD)

def add_holes_abs(l):
  HD = 2.5
  O = 2.5

  R = l.w*U + EDGE*2 - O
  B = l.h*U + EDGE*2 - O

  for i in range(1, 6):
    l.hole_abs(O, EDGE + U*i, HD)
    l.hole_abs(R, EDGE + U*i, HD)

  for i in range(1, 16):
    l.hole_abs(EDGE + U*i, O, HD)

  l.hole_abs(EDGE + U*16.5, O, HD)
  l.hole_abs(EDGE + U*17.5, O, HD)

  l.hole_abs(EDGE + U*1.25, B, HD)
  l.hole_abs(EDGE + U*2.5,  B, HD)
  l.hole_abs(EDGE + U*3.75, B, HD)

  l.hole_abs(EDGE + U*5.0,  B, HD)
  l.hole_abs(EDGE + U*6.0,  B, HD)
  l.hole_abs(EDGE + U*8.0,  B, HD)
  l.hole_abs(EDGE + U*9.0,  B, HD)
  l.hole_abs(EDGE + U*10.0, B, HD)

  l.hole_abs(EDGE + U*11.25, B, HD)
  l.hole_abs(EDGE + U*12.5,  B, HD)
  l.hole_abs(EDGE + U*13.75, B, HD)
  l.hole_abs(EDGE + U*15.0,  B, HD)
  l.hole_abs(EDGE + U*16.5,  B, HD)
  l.hole_abs(EDGE + U*17.5,  B, HD)

def add_debug_rect(l):
  l.rect(15.25, 3.5, 0.25, 0.7)

add_holes(l)
add_debug_rect(l)
l.gen_plate(EDGE)
add_holes_abs(l)

open('layout_t.svg', 'w').write(l.svg())
open('layout_t.dxf', 'w').write(l.dxf())

b = Layout(l.w, l.h)

add_holes(b, False)
add_debug_rect(b)
b.gen_plate(EDGE)
add_holes_abs(b)

open('layout_b.svg', 'w').write(b.svg())
open('layout_b.dxf', 'w').write(b.dxf())


