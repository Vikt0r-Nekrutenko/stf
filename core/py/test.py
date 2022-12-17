import sys

sys.path.insert(1, 'build/lib.win-amd64-cpython-311')
#sys.path.insert(1, 'build/lib.linux-x86_64-3.6')

import stf_py_module as rm
rm.renderer_create()

inp = rm.InputRecord(0)
n = 0
points = []

while 1:
    fps = rm.get_delay(20)
    inp = rm.poll_input(inp)

    if inp.get_type(inp) == rm.Keyboard_input_type:
        if chr(inp.get_key(inp)) == 'q':
            break
    elif inp.get_type(inp) == rm.Mouse_input_type:
        if inp.get_mouse_event(inp) == rm.LPressed_mouse_event:
            points.append([inp.get_x_cursor(inp), inp.get_y_cursor(inp)])

    rm.renderer_clear(b'*')
    rm.renderer_draw(1,1,"FPS: %f N: %d TEXT[%s] SYM[%c]", fps, n, "hello", '#')
    for point in points:
        rm.renderer_draw_pixel(point[0], point[1], b'$')

    rm.renderer_draw_colored_pixel(1,3,b'Q',rm.Cyan)
    rm.renderer_draw_text(1,4,"HELLO WORLD")
    rm.renderer_draw_float(1,5,31.992)
    rm.renderer_draw_int(1,6,120012)

    spr = rm.Sprite("2.bmp")
#    spr.loadFromBMP24(spr, "2.bmp")
    rm.renderer_draw_sprite(spr, 0, 8)

    rm.renderer_display()
    n = n + 1

rm.renderer_destroy()
