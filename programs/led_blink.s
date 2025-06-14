//set pin 0 to output
ldr x0, gpio_fsel0
ldr w1, [x0]
bic w1, w1, #0x7
orr w1, w1, #0x1
str w1, [x0]
//registers with 0 and 1 literal values for convenience
mov w1, #0
mov w2, #1
//main loop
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
delay_loop_1:
    subs x3, x3, #1
    b.ne delay_loop_1
    b led_on
//int values
gpio_fsel0:
    .int 0x3F200000
delay_value:
    .int 0x10000000