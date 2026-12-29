# SDL3-graphics/Systems Project
As part of learning SDL3 and systems programming in C. I am making a new file format called gpi images which stand for 'Gradient Pattern Images'

This is the viewer application for the image format as well as a converter. It can display jpg, jpeg, png, bmp and webp formats and can convert those to the gpi format. Also convert raw files to gpi to be displayed.

Development Phases
1 gpi display and Raw to gpi converter
2 jpg to gpi converter
3 rest of the formats
4 tests
5 packages


Without headers
raw image - 4 bytes per pixel 1024x1024 will be 4mb

gpi-block
    step width        2 byte
    gradient length - 2 byte
    start color -     1 byte
    step depth-       1 byte


    main.c -- Main window
    drawing.c -- displaying gpi file
    convert.c -- convert bmp/jpg/png/webp to gpi and store in file



HEADER
file signature:     5   4GPI4
file size:          5          
width:              2
height:             2
a channel count:    4
r channel count:    4
g channel count:    4
b channel count:    4


TAIL                ENDGPI