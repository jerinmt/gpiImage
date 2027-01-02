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

    main.c -- Main window
    drawing.c -- displaying gpi file
    convert.c -- convert bmp/jpg/png/webp to gpi and store in file

gpi-block
    rowNumber         2 byte
    step width        2 byte
    gradient length - 2 byte
    start color -     1 byte
    step depth-       1 byte

HEADER
file signature:     4   GPI1
file size:          4   bytes (File size in bytes)
width:              2   bytes (Number of pixels)
height:             2   bytes (Number of pixels)
a channel count:    4   bytes (number of a channel blocks)
r channel count:    4   bytes (number of r channel blocks)
g channel count:    4   bytes (number of g channel blocks)
b channel count:    4   bytes (number of b channel blocks)
Reserve             4   bytes

BODY
a blocks
r blocks 
g blocks
b blocks

TAIL              8 bytes  STOPGPI1