# source venv/bin/activate

import sys
import os
from PIL import Image

def convert(image):
    img = Image.open('{image}.jpg')
    converted_img = img.convert('{image}.jpg')
    os.makedirs('new')
    converted_img.save("{image}.png", 'png').path('new')
    print(f"Image {i} converted")

if (sys.path == ' '):
  for i in range(10):
    convert(os.path.join('poke', '{image}.jpg')) 