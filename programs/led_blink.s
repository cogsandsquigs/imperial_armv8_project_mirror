ldr x0, gpio_fsel0
ldr w1, [x0]
ldr w2, clear_sel
bic w1, w1, w2
ldr w2, set_sel
orr w1, w1, w2
str w1, [x0]
ldr w1, zero
ldr w2, set_pin
led_on:
    str w2, [x0, #0x1C]
    str w1, [x0, #0x1C]
    ldr x3, delay_value
delay_loop_1:
    subs x3, x3, #1
    b.ne delay_loop_1
led_off:
    str w2, [x0, #0x28]
    str w1, [x0, #0x28]
    ldr x3, delay_value
delay_loop_2:
    subs x3, x3, #1
    b.ne delay_loop_2
    b led_on
gpio_fsel0:
    .int 0x3F200000
delay_value:
    .int 0x00100000
clear_sel:
    .int 0x7000
set_sel:
    .int 0x1000
zero:
    .int 0x0
set_pin:
    .int 0x10
