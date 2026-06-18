# List available recipes.
default:
    @just --list

# Build an example (defaults to the NUCLEO-H743ZI board directory).
build board="nucleo-h743zi":
    make -C {{board}}

# Build, flash and run an example on real hardware via OnMCU; exits 0 on success.
run board="nucleo-h743zi":
    make -C {{board}} run

# Remove build artifacts for a board.
clean board="nucleo-h743zi":
    make -C {{board}} clean
