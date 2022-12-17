import sys

sys.path.insert(1, 'build/lib.win-amd64-cpython-311')
#sys.path.insert(1, 'build/lib.linux-x86_64-3.6')

import stf_py_module as rm
rm.renderer_create()

inp = rm.InputRecord(0)
n = 0

while 1:
    fps = rm.get_delay(20)
    inp = rm.poll_input(inp)
    if chr(inp.get_key(inp)) == 'q':
        break

    rm.renderer_clear(b'*')
    rm.renderer_draw(1,1,"FPS: %f N: %d TEXT[%s] SYM[%c]", fps, n, "hello", '#')
    rm.renderer_draw_pixel(1,2,b'$')
    rm.renderer_draw_colored_pixel(1,3,b'Q',3)
    rm.renderer_draw_text(1,4,"HELLO WORLD")
    rm.renderer_draw_float(1,5,31.992)
    rm.renderer_draw_int(1,6,120012)
    rm.renderer_display()
    n = n + 1

rm.renderer_destroy()
