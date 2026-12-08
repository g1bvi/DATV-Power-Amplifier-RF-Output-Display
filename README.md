# DATV-Power-Amplifier-RF-Output-Display
Arduino plus a 20x4 I2C Display to indicate RF power from a Sample Voltage on the output
The Display shows the Power Output in Watts, and the Input voltage to get this Wattage.
It also shows a bar at the bottom of the screen visualising the power output.
The code uses the arduino 5V supply as a reference so this can be measured and that value put into the code for better accuracy.
For better power indication more sample points could be added.
Do not exceed 5V on the A0 input
A 10K resistor should be added between A0 and Ground else the input will float and indicate an arbitrary value with no input .
Short the two pins on the I2C I/f to turn the backlight ON
