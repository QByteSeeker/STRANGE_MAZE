#!/bin/bash

# Save terminal actual config
stty_orig=$(stty -g)

# -icanon: ignore endline
# -echo: no print for input characters
# time 0 min 1: read one character at once
stty -icanon -echo time 0 min 1

# Hide cursor
tput civis > /dev/tty

# Execute code
./mybf game.bf

# Restore terminal config
stty "$stty_orig"

# Print cursor
tput cnorm > /dev/tty