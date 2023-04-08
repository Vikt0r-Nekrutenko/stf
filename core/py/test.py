import sys

# sys.path.insert(1, 'build/lib.win-amd64-cpython-311')
#sys.path.insert(1, 'build/lib.linux-aarch64-3.9')
# sys.path.insert(1, 'build/lib.linux-x86_64-3.6')

import stf_py_module as rm
rm.renderer_create()

inp = rm.InputRecord(0)
n = 0

while 1:
    fps = rm.get_delay(20)
    inp = rm.poll_input(inp)

    if inp.get_type(inp) == rm.Keyboard_input_type:
        if chr(inp.get_key(inp)) == 'q':
            break

    rm.renderer_clear(b' ')
    rm.renderer_draw_float(1,1,fps)

    #spr = rm.Sprite("badapp/Bad.Apple!!.full.2116173-{0}.bmp".format(n))
    #rm.renderer_draw_sprite(spr, 0, 1)

    rm.renderer_display()

    # if n > 3109:
        # n = 0
    # else:
        # n += 1

rm.renderer_destroy()
