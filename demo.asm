.profile dynamic-1
.entry start
; SUNSPIN | RGB pages 10000,1e100 | stereo 2c200 | program 2d000
start:
 lui r1,0xf3
 lui r2,0xf5
 lui r3,0xf6
 li r4,trace
 sw r4,0(r1)
 li r4,traceEnd-trace
 sw r4,4(r1)
 addi r4,r0,160
 sw r4,8(r1)
 addi r4,r0,120
 sw r4,12(r1)
 ori r4,r0,57600
 sw r4,68(r1)
 addi r5,r0,3
 sw r5,72(r1)
 li r4,model
 sw r4,80(r1)
 li r4,modelEnd-model
 sw r4,84(r1)
 addi r6,r0,1
 sw r6,88(r1)
 addi r4,r0,480
 sw r4,4(r2)
 addi r4,r0,4
 sw r4,8(r2)
 sw r6,16(r2)
 li r4,music
 sw r4,64(r3)
 li r4,musicEnd-music
 sw r4,68(r3)
 addi r4,r0,128
 sw r4,72(r3)
 addi r4,r0,2
 sw r4,76(r3)
 li r4,0x2c200
 sw r4,80(r3)
 sw r4,256(r3)
 addi r4,r0,2048
 sw r4,260(r3)
 sw r5,264(r3)
 li r4,score
 sw r4,272(r3)
 li r4,scoreEnd-score
 sw r4,276(r3)
 sw r6,280(r3)
 sw r6,0(r3)
 lui r7,0x10
 ori r8,r0,57600
frame:
 lw r4,24(r2)
 andi r4,r4,511
 sw r4,256(r1)
 sw r7,64(r1)
 sw r6,16(r1)
busy:
 wfi
 lw r4,20(r1)
 beq r4,r6,busy
 sw r7,0(r2)
 sw r6,20(r2)
 xor r7,r7,r8
 wfi
 j frame
trace:
 g.uniform g4,0
 g.fli g13,1
 g.li g12,4

 g.li g20,128
 g.add g21,g4,g20
 g.li g20,511
 g.and g21,g21,g20
 g.itof g21,g21
 g.fli g20,0.0078125
 g.fmul g21,g21,g20
 g.fli g20,2
 g.fsub g21,g21,g20
 g.fsub g22,g0,g21
 g.fmax g22,g21,g22
 g.fsub g22,g20,g22
 g.fmul g21,g21,g22
 g.fli g20,0.65
 g.fmul g3,g21,g20

 g.li g20,0
 g.add g21,g4,g20
 g.li g20,255
 g.and g21,g21,g20
 g.itof g21,g21
 g.fli g20,0.015625
 g.fmul g21,g21,g20
 g.fli g20,2
 g.fsub g21,g21,g20
 g.fsub g22,g0,g21
 g.fmax g22,g21,g22
 g.fsub g22,g20,g22
 g.fmul g21,g21,g22
 g.fli g20,0.114
 g.fmul g15,g21,g20

 g.li g20,16
 g.add g21,g4,g20
 g.li g20,63
 g.and g21,g21,g20
 g.itof g21,g21
 g.fli g20,0.0625
 g.fmul g21,g21,g20
 g.fli g20,2
 g.fsub g21,g21,g20
 g.fsub g22,g0,g21
 g.fmax g22,g21,g22
 g.fsub g22,g20,g22
 g.fmul g21,g21,g22
 g.fli g20,8
 g.fmul g5,g21,g20

 g.li g20,32
 g.add g21,g4,g20
 g.li g20,63
 g.and g21,g21,g20
 g.itof g21,g21
 g.fli g20,0.0625
 g.fmul g21,g21,g20
 g.fli g20,2
 g.fsub g21,g21,g20
 g.fsub g22,g0,g21
 g.fmax g22,g21,g22
 g.fsub g22,g20,g22
 g.fmul g21,g21,g22
 g.fli g20,8
 g.fmul g6,g21,g20

 g.li g20,0
 g.add g21,g4,g20
 g.li g20,31
 g.and g21,g21,g20
 g.itof g21,g21
 g.fli g20,0.125
 g.fmul g21,g21,g20
 g.fli g20,2
 g.fsub g21,g21,g20
 g.fsub g22,g0,g21
 g.fmax g22,g21,g22
 g.fsub g22,g20,g22
 g.fmul g21,g21,g22
 g.fli g20,1.3
 g.fmul g7,g21,g20

 g.li g20,0
 g.add g21,g4,g20
 g.li g20,127
 g.and g21,g21,g20
 g.itof g21,g21
 g.fli g20,0.03125
 g.fmul g21,g21,g20
 g.fli g20,2
 g.fsub g21,g21,g20
 g.fsub g22,g0,g21
 g.fmax g22,g21,g22
 g.fsub g22,g20,g22
 g.fmul g21,g21,g22
 g.fli g20,1
 g.fmul g29,g21,g20

 g.li g20,32
 g.add g21,g4,g20
 g.li g20,127
 g.and g21,g21,g20
 g.itof g21,g21
 g.fli g20,0.03125
 g.fmul g21,g21,g20
 g.fli g20,2
 g.fsub g21,g21,g20
 g.fsub g22,g0,g21
 g.fmax g22,g21,g22
 g.fsub g22,g20,g22
 g.fmul g21,g21,g22
 g.fli g20,1
 g.fmul g30,g21,g20

 g.itof g4,g4
 g.id g1,0
 g.id g2,1
 g.itof g1,g1
 g.itof g2,g2
 g.fli g14,79.5
 g.fsub g1,g1,g14
 g.fli g14,59.5
 g.fsub g2,g14,g2
 g.fadd g15,g15,g13
 g.fmul g2,g2,g15
 g.fmul g1,g1,g15
 g.fli g14,46
 g.fadd g2,g2,g14
 g.fmul g14,g3,g3
 g.fadd g14,g14,g13
 g.sqrt g14,g14
 g.fmul g1,g1,g14
 g.fli g8,200
 g.mov g10,g13
; paired wheel discs on z=0, radial trim and spinning wire spokes
 g.fsub g14,g0,g1
 g.fmax g14,g1,g14
 g.fli g15,28
 g.fsub g14,g14,g15
 g.fli g15,19
 g.fsub g15,g2,g15
 g.fmul g16,g14,g14
 g.fmul g17,g15,g15
 g.fadd g16,g16,g17
 g.sqrt g16,g16
 g.fli g17,19.4
 g.flt g18,g17,g16
 g.bnz g18,missWheel
 g.li g9,0x202039
 g.fli g17,16.8
 g.flt g18,g17,g16
 g.bnz g18,tire
 g.li g9,0xffeac0
 g.fli g17,15.4
 g.flt g18,g17,g16
 g.bnz g18,wheelHit
 g.li g9,0x31405a
 g.fli g17,2.7
 g.flt g18,g16,g17
 g.bnz g18,wheelHit
 g.fmul g17,g14,g29
 g.fmul g18,g15,g30
 g.fadd g17,g17,g18
 g.fmul g18,g14,g30
 g.fmul g19,g15,g29
 g.fsub g18,g18,g19
 g.fsub g19,g0,g17
 g.fmax g17,g17,g19
 g.fsub g19,g0,g18
 g.fmax g18,g18,g19
 g.fsub g19,g17,g18
 g.fsub g20,g18,g17
 g.fmax g19,g19,g20
 g.fmin g17,g17,g18
 g.fmin g17,g17,g19
 g.li g9,0x616079
 g.fli g18,0.45
 g.flt g18,g17,g18
 g.bnz g18,wheelHit
 g.mov g9,g0
 g.jmp missWheel
tire:
 g.fli g17,18.7
 g.flt g18,g17,g16
 g.bnz g18,wheelHit
 g.fli g17,0.034
 g.fmul g17,g15,g17
 g.fadd g10,g10,g17
wheelHit:
 g.fli g8,80
missWheel:
; crank arm in front of the chainwheel
 g.fli g14,5.5
 g.fmul g14,g14,g3
 g.fsub g14,g1,g14
 g.fli g15,4
 g.fadd g14,g14,g15
 g.fli g15,20
 g.fsub g15,g2,g15
 g.fmul g16,g14,g5
 g.fmul g17,g15,g6
 g.fadd g16,g16,g17
 g.flt g17,g16,g0
 g.bnz g17,crankDone
 g.fli g17,68
 g.flt g17,g17,g16
 g.bnz g17,crankDone
 g.fmul g16,g14,g6
 g.fmul g17,g15,g5
 g.fsub g16,g16,g17
 g.fmul g16,g16,g16
 g.fli g17,76
 g.flt g17,g17,g16
 g.bnz g17,crankDone
 g.fli g8,74.5
 g.li g9,0x25213c
crankDone:
 g.mov g11,g0
objects:

 g.bnz g11,upper
 g.fli g31,56
 g.flt g31,g31,g2
 g.bz g31,upper
 g.li g11,bird-model
upper:
 g.li g31,bird-model
 g.slt g31,g11,g31
 g.bnz g31,cull
 g.fli g31,42
 g.flt g31,g2,g31
 g.bz g31,headCheck
 g.li g11,feet-model
 g.jmp loadShape
headCheck:
 g.li g31,head-model
 g.slt g31,g11,g31
 g.bnz g31,cull
 g.fli g31,65
 g.flt g31,g2,g31
 g.bz g31,cull
 g.li g31,wing-model
 g.slt g31,g11,g31
 g.bz g31,cull
 g.li g11,wing-model
 g.jmp loadShape
cull:
 g.li g31,feet-model
 g.slt g31,g11,g31
 g.bz g31,loadShape
 g.add g31,g11,g12
 g.ld g15,g31,1
 g.li g31,16
 g.add g31,g11,g31
 g.ld g18,g31,1
 g.fsub g31,g2,g15
 g.fsub g20,g0,g31
 g.fmax g31,g31,g20
 g.fli g20,5
 g.fadd g18,g18,g20
 g.flt g31,g18,g31
 g.bz g31,loadShape
 g.li g31,28
 g.add g11,g11,g31
 g.jmp next
loadShape:
 g.ld g14,g11,1
 g.add g11,g11,g12
 g.ld g15,g11,1
 g.add g11,g11,g12
 g.ld g16,g11,1
 g.add g11,g11,g12
 g.ld g17,g11,1
 g.add g11,g11,g12
 g.ld g18,g11,1
 g.add g11,g11,g12
 g.ld g19,g11,1
 g.add g11,g11,g12
 g.ld g20,g11,1
 g.add g11,g11,g12
 g.li g31,bird-model
 g.slt g31,g11,g31
 g.bnz g31,static
 g.li g31,feet-model
 g.slt g31,g11,g31
 g.bz g31,legs
 g.li g31,scarf-model
 g.slt g31,g11,g31
 g.bnz g31,bob
 g.li g31,wing-model
 g.slt g31,g11,g31
 g.bz g31,bob
 g.fli g31,0.45
 g.fmul g31,g31,g6
 g.fadd g15,g15,g31
bob:
 g.fadd g15,g15,g7
 g.jmp static
legs:
 g.mov g21,g5
 g.mov g22,g6
 g.flt g31,g16,g0
 g.bz g31,near
 g.fsub g21,g0,g5
 g.fsub g22,g0,g6
near:
 g.li g31,shins-model
 g.slt g31,g11,g31
 g.bnz g31,foot
 g.fli g23,0.5
 g.fmul g21,g21,g23
 g.fmul g22,g22,g23
 g.fsub g18,g18,g22
 g.fsub g20,g20,g21
 g.fdiv g20,g20,g18
foot:
 g.fadd g14,g14,g21
 g.fadd g15,g15,g22
static:
 g.fsub g22,g2,g15
 g.fsub g31,g0,g22
 g.fmax g31,g31,g22
 g.flt g31,g18,g31
 g.bnz g31,next
; inverse affine transform into unit ball coordinates
 g.fmul g20,g20,g22
 g.fadd g14,g14,g20
 g.fli g23,80
 g.fmul g21,g23,g3
 g.fsub g21,g1,g21
 g.fsub g21,g21,g14
 g.fsub g23,g23,g16
 g.fdiv g21,g21,g17
 g.fdiv g22,g22,g18
 g.fdiv g23,g23,g19
 g.fdiv g24,g3,g17
 g.mov g25,g0
 g.fli g26,-1
 g.fdiv g26,g26,g19
 g.mov g27,g0
 g.mov g28,g0
 g.mov g29,g0
 g.mov g30,g13
 g.sphere g31,g21,g24,g27
 g.flt g27,g31,g0
 g.bnz g27,next
 g.flt g27,g31,g8
 g.bz g27,next
 g.mov g8,g31
 g.ld g9,g11,1
 g.vscale g24,g24,g8
 g.vadd g21,g21,g24
 g.fli g24,-0.42
 g.fli g25,0.76
 g.fli g26,0.49
 g.dot3 g10,g21,g24
 g.fli g24,0.46
 g.fmul g10,g10,g24
 g.fli g24,0.8
 g.fadd g10,g10,g24
next:
 g.add g11,g11,g12
 g.li g31,modelEnd-model
 g.slt g31,g11,g31
 g.bz g31,finished
 g.li g31,feet-model
 g.slt g31,g11,g31
 g.bnz g31,objects
 g.fli g31,52
 g.flt g31,g2,g31
 g.bz g31,loadShape
finished:
 g.bnz g9,paint

; A periodic line of bent palms in the middle distance
 g.fli g14,9
 g.flt g14,g2,g14
 g.bnz g14,horizon
 g.fli g14,0.5
 g.fmul g14,g14,g4
 g.fli g15,56
 g.fmul g15,g15,g3
 g.fadd g14,g14,g15
 g.fadd g14,g14,g1
 g.fli g15,321
 g.fadd g14,g14,g15
 g.ftoi g15,g14
 g.li g16,128
 g.and g15,g15,g16
 g.itof g15,g15
 g.fli g16,0.18
 g.fmul g15,g15,g16
 g.fli g16,74
 g.fsub g16,g16,g15
 g.fsub g15,g2,g16
 g.ftoi g16,g14
 g.li g17,127
 g.and g16,g16,g17
 g.itof g16,g16
 g.fli g17,64
 g.fsub g16,g16,g17
 g.flt g17,g0,g15
 g.bnz g17,leaves
 g.fmul g17,g15,g15
 g.fli g18,0.0032
 g.fmul g17,g17,g18
 g.fsub g17,g16,g17
 g.fsub g18,g0,g17
 g.fmax g18,g18,g17
 g.fli g19,-0.029
 g.fmul g19,g19,g15
 g.fli g20,1.9
 g.fadd g19,g19,g20
 g.flt g18,g18,g19
 g.bz g18,leaves
 g.li g9,0x713651
 g.fli g18,0.115
 g.fmul g17,g17,g18
 g.fsub g10,g13,g17
 g.jmp paint
leaves:
 g.fsub g17,g0,g16
 g.fmax g17,g16,g17
 g.fli g18,29
 g.flt g18,g18,g17
 g.bnz g18,horizon
 g.fli g18,0.058
 g.fli g19,1.38
 g.fli g20,0.12
 g.li g24,3
 g.li g25,1
frond:
 g.fmul g21,g17,g18
 g.fsub g21,g19,g21
 g.fmul g21,g21,g17
 g.fsub g21,g21,g15
 g.fsub g22,g0,g21
 g.fmax g21,g21,g22
 g.fmul g22,g17,g20
 g.fli g23,3.7
 g.fsub g22,g23,g22
 g.flt g21,g21,g22
 g.bnz g21,green
 g.fli g23,0.69
 g.fsub g19,g19,g23
 g.fli g23,0.71
 g.fmul g18,g18,g23
 g.sub g24,g24,g25
 g.bnz g24,frond
 g.jmp horizon
green:
 g.li g9,0x164356
 g.itof g24,g24
 g.fli g23,0.27
 g.fmul g24,g24,g23
 g.fli g23,0.54
 g.fadd g10,g24,g23
 g.jmp paint
horizon:

; sunset and parallax
 g.fli g14,43
 g.fsub g15,g2,g14
 g.fli g14,32
 g.fmul g14,g14,g3
 g.fadd g16,g1,g14
 g.fli g14,51
 g.fadd g16,g16,g14
 g.flt g17,g15,g0
 g.bnz g17,sea

; distant flying gulls, two flocks over the water
 g.fli g17,0.25
 g.fmul g17,g17,g4
 g.fadd g17,g17,g16
 g.ftoi g17,g17
 g.li g18,127
 g.and g17,g17,g18
 g.itof g17,g17
 g.fli g18,41
 g.fsub g17,g17,g18
 g.fli g18,37
 g.fsub g18,g15,g18
 g.li g19,3
flock:
 g.fsub g20,g0,g17
 g.fmax g20,g17,g20
 g.fli g21,5.5
 g.flt g21,g20,g21
 g.bz g21,flockNext
 g.fli g21,0.205
 g.fmul g21,g21,g20
 g.fli g22,1.21
 g.fsub g21,g22,g21
 g.fmul g21,g21,g20
 g.fli g22,0.15
 g.fmul g22,g22,g7
 g.fmul g22,g22,g20
 g.fadd g21,g21,g22
 g.fsub g21,g21,g18
 g.fsub g22,g0,g21
 g.fmax g21,g21,g22
 g.fli g22,0.7
 g.flt g21,g21,g22
 g.bz g21,flockNext
 g.li g9,0x633b5c
 g.jmp paint
flockNext:
 g.fli g20,13
 g.fsub g17,g17,g20
 g.fli g20,5
 g.fadd g18,g18,g20
 g.li g20,1
 g.sub g19,g19,g20
 g.bnz g19,flock
; high streaks of peach cirrus
 g.fli g17,0.5
 g.fmul g17,g17,g4
 g.fadd g17,g17,g16
 g.ftoi g17,g17
 g.li g18,127
 g.and g17,g17,g18
 g.itof g17,g17
 g.fli g18,66
 g.fsub g17,g17,g18
 g.fmul g17,g17,g17
 g.fli g18,0.00078
 g.fmul g17,g17,g18
 g.fli g18,49
 g.fsub g18,g15,g18
 g.fmul g18,g18,g18
 g.fli g19,0.32
 g.fmul g18,g18,g19
 g.fadd g17,g17,g18
 g.flt g17,g17,g13
 g.bz g17,sky
 g.li g9,0xec9c98
 g.jmp paint
sky:
 g.fli g21,1.06
 g.fli g22,0.79
 g.fli g23,0.52
 g.fli g24,-0.009
 g.fli g25,-0.007
 g.fli g26,0.004
 g.vscale g24,g24,g15
 g.vadd g21,g21,g24
 g.fli g14,18
 g.fsub g17,g15,g14
 g.fmul g17,g17,g17
 g.fmul g18,g16,g16
 g.fadd g17,g17,g18
 g.fli g18,195
 g.flt g19,g17,g18
 g.bz g19,glow
 g.li g9,0xfffaca
 g.jmp paint
glow:
 g.rsqrt g17,g17
 g.fli g18,3
 g.fmul g17,g17,g18
 g.fadd g21,g21,g17
 g.fadd g22,g22,g17
 g.jmp output
sea:
 g.fli g14,16
 g.flt g14,g2,g14
 g.bnz g14,sand

; little lateen sail, just below the horizon
 g.fli g18,0.25
 g.fmul g18,g18,g4
 g.fadd g18,g18,g16
 g.ftoi g18,g18
 g.li g19,127
 g.and g18,g18,g19
 g.itof g18,g18
 g.fli g19,95
 g.fsub g18,g18,g19
 g.fsub g19,g0,g18
 g.fmax g19,g18,g19
 g.fli g20,8
 g.flt g20,g19,g20
 g.bz g20,water
 g.fli g20,-8
 g.flt g20,g15,g20
 g.bnz g20,water
 g.fli g20,-6
 g.flt g20,g15,g20
 g.bz g20,sail
 g.li g9,0x513951
 g.jmp paint
sail:
 g.fli g20,-0.85
 g.fmul g20,g20,g15
 g.flt g20,g19,g20
 g.bz g20,water
 g.li g9,0xfffbea
 g.flt g20,g0,g18
 g.bnz g20,paint
 g.li g9,0xf54a35
 g.jmp paint
water:
 g.fli g18,0.021
 g.fmul g18,g15,g18
 g.fsub g10,g13,g18
 g.li g9,0x1987a5
 g.ftoi g14,g2
 g.li g17,1597334677
 g.mul g14,g14,g17
 g.li g17,31
 g.and g14,g14,g17
 g.itof g14,g14
 g.fli g17,0.25
 g.fmul g17,g4,g17
 g.fadd g17,g17,g16
 g.fadd g17,g17,g14
 g.ftoi g17,g17
 g.li g18,15
 g.and g17,g17,g18
 g.li g18,2
 g.slt g17,g17,g18
 g.bz g17,reflection
 g.li g9,0x59c9c4
reflection:
 g.fsub g17,g0,g16
 g.fmax g17,g17,g16
 g.fli g18,0.61
 g.fmul g14,g14,g18
 g.flt g17,g17,g14
 g.bz g17,paint
 g.li g9,0xffde90
 g.jmp paint
sand:
 g.li g9,0xfff4cf
 g.fli g14,14
 g.flt g14,g14,g2
 g.bnz g14,paint
 g.li g9,0xffc480
 g.fli g14,6
 g.flt g14,g14,g2
 g.bnz g14,paint
 g.li g9,0xcb7455
 g.fli g14,2
 g.fmul g14,g14,g4
 g.fadd g14,g14,g1
 g.fli g15,0.45
 g.fmul g15,g15,g2
 g.fadd g14,g14,g15
 g.ftoi g14,g14
 g.li g15,15
 g.and g14,g14,g15
 g.bz g14,shadow
 g.li g9,0xf49c68
shadow:
 g.fmul g14,g1,g1
 g.fmul g15,g2,g2
 g.fli g16,165
 g.fmul g15,g15,g16
 g.fadd g14,g14,g15
 g.fli g15,2100
 g.flt g14,g14,g15
 g.bz g14,paint
 g.li g9,0x7c4552

paint:
 g.li g14,255
 g.li g15,8
 g.and g23,g9,g14
 g.shr g9,g9,g15
 g.and g22,g9,g14
 g.shr g21,g9,g15
 g.itof g21,g21
 g.itof g22,g22
 g.itof g23,g23
 g.fli g14,0.003921569
 g.fmul g10,g10,g14
 g.vscale g21,g21,g10
 g.fli g15,0.018
 g.fadd g23,g23,g15
output:
 g.id g1,2
 g.rgb g21,g1,0
 g.end
traceEnd:
model:
; x y z, half axes, dx/dy, pigment
.float -16, 20, 0, 16, 1.65, 1.6, 0
.word 0xd82948
.float -20, 30, 0, 2.1, 13, 1.7, 0.74
.word 0xff3443
.float -8, 32, 0, 2, 14, 1.8, -0.33
.word 0xed2140
.float 6, 40, 0, 17, 1.7, 1.8, 0
.word 0xff3945
.float 8, 30, 0, 2.8, 12, 2, 1.22
.word 0xfe3040
.float 23, 33, 0, 1.8, 16, 1.8, -0.33
.word 0xff3740
.float 22, 47, 0, 1.3, 7, 1.3, 0.55
.word 0x39415a
.float 22, 53, 0, 5, 1.6, 7, 0
.word 0x272339
.float -12, 45, 0, 8, 2.5, 5, 0
.word 0x34233b
.float -4, 20, 2, 5, 5, 2, 0
.word 0x333251
.float -4, 20, 4, 2.8, 2.8, 1, 0
.word 0xffc245
.float -16, 23.5, 3, 13, 0.65, 0.8, 0
.word 0x44324a
.float -16, 16.5, 3, 13, 0.65, 0.8, 0
.word 0x44324a
.float 22, 47, 2, 3, 3, 3, 0
.word 0xffc046
.float 24, 47, 3, 2, 2, 2, 0
.word 0xfff8a7
bird:
.float -13, 58, 0, 21, 13, 12, -0.21
.word 0xfffbe6
.float -29, 61, 0, 12, 4, 6, -1.5
.word 0x283754
.float 2, 69, 0, 8, 17, 7, 0.19
.word 0xfffbe6
head:
.float 5, 83, 0, 11, 11, 10, 0
.word 0xfffdeb
.float -3, 90, 0, 8, 2.6, 4, -0.9
.word 0xfffdeb
.float -5, 86, 0, 7, 2.2, 4, 0.4
.word 0xfffdeb
.float 23, 76, 0, 16, 7.8, 6, 0.8
.word 0xff8825
.float 24, 80, 0, 18, 1.5, 7, 0
.word 0x9f3528
.float 24, 82, 0, 19, 2.8, 7, -0.8
.word 0xffbc28
.float 41, 80, 0, 1.6, 3, 2, 0.3
.word 0xfa6623
.float 8, 87, 8, 4.4, 4.4, 2, 0
.word 0xffbc39
.float 8, 87, 9, 3.1, 3.4, 2, 0
.word 0x192040
.float 9, 88, 11, 1, 1, 1, 0
.word 0xffffff
.float 8, 87, -8, 4.4, 4.4, 2, 0
.word 0xffbc39
.float 8, 87, -9, 3.1, 3.4, 2, 0
.word 0x192040
.float -1, 88, 8, 2.7, 1.2, 2, -0.6
.word 0xffc571
.float 11, 76, 5, 3, 1.8, 1, 0
.word 0xff5627
.float 1, 71, 0, 9, 3, 8, 0
.word 0xed1641
scarf:
.float -14, 73, -3, 16, 2.8, 2, -2
.word 0xed1641
.float -27, 75, -3, 9, 2.4, 2, 2
.word 0xff294b
wing:
.float -14, 59, 10, 15, 8, 5, -0.65
.word 0xc9dfec
.float -22, 58, 13, 10, 3, 3, -0.8
.word 0x283451
.float -19, 55, 13, 10, 3, 3, -0.8
.word 0x364569
.float -16, 61, 14, 12, 5.5, 3, -0.5
.word 0xffffee
.float 6, 57, 10, 16, 3.8, 4, -1.6
.word 0xfffbe6
.float 19, 55, 9, 5, 3, 3, 0
.word 0x344561
feet:
.float -2, 23, 7, 7, 2.7, 4, 0
.word 0xff8a16
.float -2, 23, -7, 7, 2.7, 4, 0
.word 0xff8a16
.float -4, 20, 7, 5, 1.2, 3, 0
.word 0x292644
.float -4, 20, -7, 5, 1.2, 3, 0
.word 0x292644
shins:
.float -6, 36, 7, 2, 14, 2, -2
.word 0xff8620
.float -6, 36, -7, 2, 14, 2, -2
.word 0xff8620
modelEnd:
music:
; One lane per sample. 32 eighths at 112.5 BPM, wrapped 32-bit phase.
 g.uniform g1,14
 g.id g2,2
 g.add g1,g1,g2
 g.li g3,409600
 g.add g1,g1,g3
 g.li g3,12800
 g.itof g4,g1
 g.itof g5,g3
 g.fdiv g4,g4,g5
 g.ftoi g6,g4
 g.mul g7,g6,g3
 g.sub g7,g1,g7
 g.itof g8,g6
 g.fsub g8,g4,g8
 g.fli g9,1
 g.fsub g10,g9,g8
 g.fmul g11,g10,g10
 g.fli g12,90
 g.fmul g12,g12,g8
 g.fmin g12,g12,g9
 g.fmul g11,g11,g12
 g.li g13,31
 g.li g14,2
 g.fli g15,0.0000000004656612873
 g.fli g16,4
 g.mov g27,g0
 g.mov g28,g0
 g.li g17,0
 g.sub g17,g6,g17
 g.and g17,g17,g13
 g.li g18,128
 g.add g17,g17,g18
 g.ldb g17,g17,1
 g.shl g17,g17,g14
 g.ld g17,g17,1
 g.mul g17,g17,g7
 g.itof g18,g17
 g.fmul g18,g18,g15
 g.fsub g19,g0,g18
 g.fmax g19,g19,g18
 g.fsub g19,g9,g19
 g.fmul g18,g18,g19
 g.fmul g18,g18,g16
 g.add g17,g17,g17
 g.itof g20,g17
 g.fmul g20,g20,g15
 g.fsub g19,g0,g20
 g.fmax g19,g19,g20
 g.fsub g19,g9,g19
 g.fmul g20,g20,g19
 g.fmul g20,g20,g16
 g.fli g19,0.16
 g.fmul g20,g20,g19
 g.fmul g20,g20,g11
 g.fadd g18,g18,g20
 g.fmul g18,g18,g10
 g.fmul g18,g18,g12
 g.fli g19,0.29
 g.fmul g19,g19,g18
 g.fadd g27,g27,g19
 g.fli g19,0.29
 g.fmul g19,g19,g18
 g.fadd g28,g28,g19
 g.li g17,0
 g.sub g17,g6,g17
 g.and g17,g17,g13
 g.li g18,160
 g.add g17,g17,g18
 g.ldb g17,g17,1
 g.shl g17,g17,g14
 g.ld g17,g17,1
 g.mul g17,g17,g7
 g.itof g18,g17
 g.fmul g18,g18,g15
 g.fsub g19,g0,g18
 g.fmax g19,g19,g18
 g.fsub g19,g9,g19
 g.fmul g18,g18,g19
 g.fmul g18,g18,g16
 g.add g17,g17,g17
 g.itof g20,g17
 g.fmul g20,g20,g15
 g.fsub g19,g0,g20
 g.fmax g19,g19,g20
 g.fsub g19,g9,g19
 g.fmul g20,g20,g19
 g.fmul g20,g20,g16
 g.fli g19,0.33
 g.fmul g20,g20,g19
 g.fmul g20,g20,g11
 g.fadd g18,g18,g20
 g.fmul g18,g18,g11
 g.fmul g18,g18,g12
 g.fli g19,0.114
 g.fmul g19,g19,g18
 g.fadd g27,g27,g19
 g.fli g19,0.07
 g.fmul g19,g19,g18
 g.fadd g28,g28,g19
 g.li g17,1
 g.sub g17,g6,g17
 g.and g17,g17,g13
 g.li g18,160
 g.add g17,g17,g18
 g.ldb g17,g17,1
 g.shl g17,g17,g14
 g.ld g17,g17,1
 g.mul g17,g17,g7
 g.itof g18,g17
 g.fmul g18,g18,g15
 g.fsub g19,g0,g18
 g.fmax g19,g19,g18
 g.fsub g19,g9,g19
 g.fmul g18,g18,g19
 g.fmul g18,g18,g16
 g.add g17,g17,g17
 g.itof g20,g17
 g.fmul g20,g20,g15
 g.fsub g19,g0,g20
 g.fmax g19,g19,g20
 g.fsub g19,g9,g19
 g.fmul g20,g20,g19
 g.fmul g20,g20,g16
 g.fli g19,0.24
 g.fmul g20,g20,g19
 g.fmul g20,g20,g11
 g.fadd g18,g18,g20
 g.fmul g18,g18,g11
 g.fmul g18,g18,g12
 g.fli g19,0.045
 g.fmul g19,g19,g18
 g.fadd g27,g27,g19
 g.fli g19,0.075
 g.fmul g19,g19,g18
 g.fadd g28,g28,g19
 g.li g17,0
 g.sub g17,g6,g17
 g.and g17,g17,g13
 g.li g18,192
 g.add g17,g17,g18
 g.ldb g17,g17,1
 g.shl g17,g17,g14
 g.ld g17,g17,1
 g.mul g17,g17,g7
 g.itof g18,g17
 g.fmul g18,g18,g15
 g.fsub g19,g0,g18
 g.fmax g19,g19,g18
 g.fsub g19,g9,g19
 g.fmul g18,g18,g19
 g.fmul g18,g18,g16
 g.add g17,g17,g17
 g.itof g20,g17
 g.fmul g20,g20,g15
 g.fsub g19,g0,g20
 g.fmax g19,g19,g20
 g.fsub g19,g9,g19
 g.fmul g20,g20,g19
 g.fmul g20,g20,g16
 g.fli g19,0.35
 g.fmul g20,g20,g19
 g.fmul g20,g20,g11
 g.fadd g18,g18,g20
 g.fmul g18,g18,g11
 g.fmul g18,g18,g12
 g.fli g19,0.17
 g.fmul g19,g19,g18
 g.fadd g27,g27,g19
 g.fli g19,0.195
 g.fmul g19,g19,g18
 g.fadd g28,g28,g19
 g.li g17,3
 g.sub g17,g6,g17
 g.and g17,g17,g13
 g.li g18,192
 g.add g17,g17,g18
 g.ldb g17,g17,1
 g.shl g17,g17,g14
 g.ld g17,g17,1
 g.mul g17,g17,g7
 g.itof g18,g17
 g.fmul g18,g18,g15
 g.fsub g19,g0,g18
 g.fmax g19,g19,g18
 g.fsub g19,g9,g19
 g.fmul g18,g18,g19
 g.fmul g18,g18,g16
 g.add g17,g17,g17
 g.itof g20,g17
 g.fmul g20,g20,g15
 g.fsub g19,g0,g20
 g.fmax g19,g19,g20
 g.fsub g19,g9,g19
 g.fmul g20,g20,g19
 g.fmul g20,g20,g16
 g.fli g19,0.2
 g.fmul g20,g20,g19
 g.fmul g20,g20,g11
 g.fadd g18,g18,g20
 g.fmul g18,g18,g11
 g.fmul g18,g18,g12
 g.fli g19,0.066
 g.fmul g19,g19,g18
 g.fadd g27,g27,g19
 g.fli g19,0.032
 g.fmul g19,g19,g18
 g.fadd g28,g28,g19
 g.li g17,6
 g.sub g17,g6,g17
 g.and g17,g17,g13
 g.li g18,192
 g.add g17,g17,g18
 g.ldb g17,g17,1
 g.shl g17,g17,g14
 g.ld g17,g17,1
 g.mul g17,g17,g7
 g.itof g18,g17
 g.fmul g18,g18,g15
 g.fsub g19,g0,g18
 g.fmax g19,g19,g18
 g.fsub g19,g9,g19
 g.fmul g18,g18,g19
 g.fmul g18,g18,g16
 g.add g17,g17,g17
 g.itof g20,g17
 g.fmul g20,g20,g15
 g.fsub g19,g0,g20
 g.fmax g19,g19,g20
 g.fsub g19,g9,g19
 g.fmul g20,g20,g19
 g.fmul g20,g20,g16
 g.fli g19,0.1
 g.fmul g20,g20,g19
 g.fmul g20,g20,g11
 g.fadd g18,g18,g20
 g.fmul g18,g18,g11
 g.fmul g18,g18,g12
 g.fli g19,0.018
 g.fmul g19,g19,g18
 g.fadd g27,g27,g19
 g.fli g19,0.041
 g.fmul g19,g19,g18
 g.fadd g28,g28,g19
; swung accents, swept kick and decaying shaker
 g.li g17,3
 g.and g17,g6,g17
 g.li g18,1
 g.and g18,g17,g18
 g.fmul g19,g11,g11
 g.fmul g20,g19,g19
 g.fmul g21,g20,g20
 g.li g22,1597334677
 g.mul g23,g1,g22
 g.li g24,16
 g.shr g24,g23,g24
 g.xor g23,g23,g24
 g.mul g23,g23,g22
 g.itof g23,g23
 g.fmul g23,g23,g15
 g.fli g24,0.115
 g.fmul g21,g21,g24
 g.bnz g18,hat
 g.fli g24,0.21
 g.fmul g24,g24,g19
 g.bz g17,kick
 g.fadd g21,g21,g24
kick:
 g.fli g24,0.35
 g.fadd g24,g8,g24
 g.fdiv g24,g8,g24
 g.fli g25,1.65
 g.fmul g24,g24,g25
 g.fli g25,13.6
 g.fmul g25,g25,g8
 g.fadd g24,g24,g25
 g.ftoi g25,g24
 g.itof g25,g25
 g.fsub g24,g24,g25
 g.fadd g24,g24,g24
 g.fsub g24,g24,g9
 g.fsub g25,g0,g24
 g.fmax g25,g25,g24
 g.fsub g25,g9,g25
 g.fmul g24,g24,g25
 g.fmul g24,g24,g19
 g.fli g25,1.16
 g.fmul g24,g24,g25
 g.fadd g27,g27,g24
 g.fadd g28,g28,g24
hat:
 g.fmul g23,g23,g21
 g.fadd g27,g27,g23
 g.fadd g28,g28,g23
 g.li g3,3
 g.shl g2,g2,g3
 g.st g27,g2,0
 g.li g3,4
 g.add g2,g2,g3
 g.st g28,g2,0
 g.end
musicEnd:
score:
.word 0, 6569170, 9842633, 8768789, 13138339, 5852465, 7373644, 7812103, 11704930, 15624207, 19685267, 23409859, 29494575, 35075158, 39370534, 46819719, 58989149, 70150316, 78741067, 52553357, 44191930, 26276679, 22095965, 17537579, 14747287, 11047982, 8276635, 33106541, 31248413, 62496826, 49603764, 12400941
.byte 1, 0, 2, 1, 0, 2, 5, 25, 3, 0, 4, 3, 0, 4, 23, 25, 5, 0, 3, 5, 0, 3, 25, 5, 2, 0, 6, 2, 0, 6, 2, 31
.byte 9, 11, 12, 10, 9, 11, 12, 10, 22, 21, 12, 10, 22, 21, 12, 10, 24, 23, 22, 21, 24, 23, 22, 21, 23, 30, 12, 27, 23, 30, 12, 27
.byte 15, 16, 0, 18, 0, 17, 16, 15, 20, 0, 13, 0, 14, 0, 19, 20, 15, 0, 16, 17, 0, 16, 0, 19, 14, 12, 0, 13, 0, 14, 0, 30
scoreEnd:
