import sys

sys.path.insert(1, 'build/lib.win-amd64-cpython-311')
#sys.path.insert(1, 'build/lib.linux-x86_64-3.6')

import stf_py_module as rm
rm.renderer_create()
#inp = rm.InputRecord()
n = 0

while 1:
    fps = 0.732#rm.get_delay(20)
#    inp = rm.poll_input(inp)
#    if chr(inp.key) == 'q':
#        break

    rm.renderer_clear(b'*')
    rm.renderer_draw(1,1,"FPS: %f N: %d TEXT[%s] SYM[%c]", fps, n, "hello", '#')
#    rm.renderer_draw(1,1,"FPS: %f SYM: %d", fps, inp.key)
    rm.renderer_display()
    n = n + 1

rm.renderer_destroy()
