#define MACHINE_CHIPSET RTL8372
#include "machine_defs.h"

/*
 * HYWS-SGT0204S on 2G5F4_10G2_V1.04 (RTL8372, 4 x 2.5G + 2 x SFP+).
 * flash_sio = 1: this board's flash is not usable in DIO mode.
 *
 * Same 2G5F4_10G2 family as the V1.01 board, but the two SFP cages use
 * different detect pins: the left cage (SDS1) is on GPIO38 and the right one
 * (SDS0) on GPIO37, where V1.01 has them on GPIO30/GPIO50.
 *
 * Known open issue: three LEDs on the front panel do not behave as the stock
 * firmware does; the lamp layout was measured (see .led_mux) but not fully
 * resolved.
 */

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.log_to_phys_port = { NOP, NOP, NOP, 6, 1, 2, 3, 4, 5 },
	/* Right SFP cage (physical port 6) is on SDS0 */
	.sds_settings[0].usage = SDS_SFP,
	.sds_settings[0].sds_settings_t.sfp.pin_detect = GPIO37,
	.sds_settings[0].sds_settings_t.sfp.pin_los = GPIO10_LED10,
	.sds_settings[0].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[0].sds_settings_t.sfp.i2c = I2CBUS( GPIO41_I2C_SDA3_MDIO1, GPIO40_I2C_SCL3_MDC1 ),
	/* Left SFP cage (physical port 5) is on SDS1 */
	.sds_settings[1].usage = SDS_SFP,
	.sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
	.sds_settings[1].sds_settings_t.sfp.pin_los = GPIO37,
	.sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
	.sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),
	.reset_pin = GPIO_NA,
	.flash_sio = 1,
	.high_leds = { .mux = LED_27 | LED_28_SYS | LED_29, .enable = LED_27 | LED_28_SYS | LED_29 },
	/* logical 3 = SFP2, logical 4-7 = copper 1-4, logical 8 = SFP1 */
	.port_led_set = { 0, 0, 0, 1, 0, 0, 0, 0, 1 },
	.led_sets = {
		{ /* copper: LED0 white 2.5G, LED1 blue 1G/100M/10M */
			LEDS_2G5 | LEDS_LINK | LEDS_ACT,
			LEDS_1G | LEDS_100M | LEDS_10M | LEDS_LINK | LEDS_ACT,
			0,
			0
		},
		{ /* SFP: one lamp per cage (pad 8 = SFP2, pad 26 = SFP1), both on
		     * LED0, so any link speed lights the lamp. */
			LEDS_10G | LEDS_1G | LEDS_2G5 | LEDS_LINK | LEDS_ACT,
			0,
			0,
			0
		},
		{ 0, 0, 0, 0 },
		{ 0, 0, 0, 0 },
	},
	.led_mux_custom = 1,
	/* Index is the DECIMAL pad number; each value is (logical << 2) | ledid.
	 * 0x3f disables the pad. Measured lamp layout on 2G5F4_10G2_V1.04:
	 *   pad  8 = SFP2 10G          pad  9 = 1 white
	 *   pad 10 = 1 blue            pad 12 = 2 white
	 *   pad 15 = 2 blue            pad 18 = 3 white
	 *   pad 21 = 3 blue            pad 24 = 4 white
	 *   pad 25 = 4 blue            pad 26 = SFP1
	 */
	.led_mux = {
		0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f, 0x3f,	/* pads 0-7  */
		0x0c, 0x10, 0x11, 0x3f,					/* pads 8-11 */
		0x14, 0x3f, 0x3f, 0x15,					/* pads 12-15 */
		0x3f, 0x3f, 0x18, 0x3f,					/* pads 16-19 */
		0x3f, 0x19, 0x3f, 0x3f,					/* pads 20-23 */
		0x1c, 0x1d, 0x20, 0x3f					/* pads 24-27 */
	},
};

MACHINE_CUSTOM_INIT(
	reg_bit_set(RTL837X_REG_LED_GLB_IO_EN, 6);
)
