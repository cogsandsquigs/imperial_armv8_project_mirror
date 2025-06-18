mov x0, x31
ldr w1, gpio_base_hi
ldr w2, shift_16
mul x0, x1, x2
ldr w2, [x0, #0x04]
ldr w3, clear_sel
bic w2, w2, w3
ldr w3, set_sel
orr w2, w2, w3
str w2, [x0, #0x04]
ldr w4, set_pin
loop:
    str w4, [x0, #0x1C]
    ldr w5, delay_value
delay1:
    subs w5, w5, #1
    b.ne delay1
    str w4, [x0, #0x28]
    ldr w5, delay_value
delay2:
    subs w5, w5, #1
    b.ne delay2
    b loop
gpio_base_hi:
    .int 0x3F20
shift_16:
    .int 0x10000
clear_sel:
    .int 0x00E00000
set_sel:
    .int 0x00200000
set_pin:
    .int 0x00020000
delay_value:
    .int 0x20000000