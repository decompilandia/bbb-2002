import struct,os
data=open('extracted/BBB.DAT','rb').read()
def parse(off,name):
    magic,imgs,tiles,secs,block=struct.unpack('<5I',data[off:off+20])
    print(name,'header',magic,imgs,tiles,secs,block)
    p=off+20
    os.makedirs('extracted/sprites',exist_ok=True)
    for i in range(imgs):
        tw,th,tx,ty,flags=struct.unpack('<5I',data[p:p+20]); p+=20
        w,h=tw*tx,th*ty
        print(i,w,h,flags,'at',hex(p))
        raw=data[p:p+w*h*2]; p+=w*h*2
        if len(raw)<w*h*2: break
        out=bytearray()
        for (v,) in struct.iter_unpack('<H',raw):
            out+=bytes((((v>>11)&31)*255//31,((v>>5)&63)*255//63,(v&31)*255//31))
        open(f'extracted/sprites/{name}-{i}.ppm','wb').write(f'P6\n{w} {h}\n255\n'.encode()+out)
    print('end',hex(p))
parse(0x1b4,'graph_load')
parse(0x961dc,'graph')
