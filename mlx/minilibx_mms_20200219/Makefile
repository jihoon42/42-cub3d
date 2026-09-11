# MiniLibX mms (Metal) 20200219, Makefile adapted for current Swift drivers.
#
# The original rule compiled each module with "-c -o X.swiftmodule
# -emit-module", which the Swift 6 driver rejects ("multiple producers for
# output X.swiftmodule"). Modules are now emitted with -emit-module-path and
# the objects compiled separately. Module order matters: mlx_window imports
# mlx_image, mlx_init imports both, interface imports all three.

MODULE_SRC= mlx_image.swift mlx_window.swift mlx_init.swift
MODULE_OBJ=$(MODULE_SRC:.swift=.swiftmodule)

SRC= interface.swift $(MODULE_SRC)
OBJ=$(SRC:.swift=.o)

C_SRC= mlx_xpm.c mlx_png.c mlx_string_put.c
C_OBJ=$(C_SRC:.c=.o)
CFLAGS=-O3

NAME=libmlx.dylib

INC=-I.
#OPTI=-Ounchecked

all: $(NAME)

$(NAME): $(MODULE_OBJ) $(OBJ) $(C_OBJ)
	swiftc $(OPTI) $(INC) -o $(NAME) -emit-library $(OBJ) $(C_OBJ) -lz

%.swiftmodule: %.swift
	swiftc $(OPTI) $(INC) -parse-as-library -module-name $* -emit-module \
		-emit-module-path $@ $<

%.o: %.swift
	swiftc $(OPTI) $(INC) -parse-as-library -module-name $* -c $< -o $@

%.o: %.c
	cc $(CFLAGS) -c $< -o $@

mlx_window.swiftmodule: mlx_image.swiftmodule
mlx_init.swiftmodule: mlx_window.swiftmodule mlx_image.swiftmodule
$(OBJ): $(MODULE_OBJ)

clean:
	rm -f $(NAME) $(OBJ) $(MODULE_OBJ) $(C_OBJ) *.swiftdoc *.swiftsourceinfo \
		*.abi.json *~

.PHONY: all clean
