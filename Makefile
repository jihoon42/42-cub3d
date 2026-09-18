# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sjoung <sjoung@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/09 22:00:00 by jkim2             #+#    #+#              #
#    Updated: 2026/09/14 17:20:13 by sjoung           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        := cub3D
CC          := cc
CFLAGS      := -Wall -Wextra -Werror
UNAME_S     := $(shell uname -s)

INC_DIR     := includes
SRC_DIR     := srcs
OBJ_DIR     := obj
LIBFT_DIR   := libft
LIBFT       := $(LIBFT_DIR)/libft.a
MLX_ROOT    := mlx

# ---------------------------------------------------------------------------
# Platform: both MiniLibX flavours live under mlx/ as sources (same rule as
# libft: the sources and their own Makefile are in the repo and built by it).
# macOS uses the Metal (mms) version, which only ships as a dynamic library:
# it is copied next to the executable (and @executable_path is added to the
# rpath), so run ./cub3D from the project root. Linux uses minilibx-linux
# (X11). Only the current platform's MiniLibX is ever built.
# ---------------------------------------------------------------------------
ifeq ($(UNAME_S),Darwin)
    PLATFORM  := macos
    MLX_DIR   := $(MLX_ROOT)/minilibx_mms_20200219
    MLX_LIB   := $(MLX_DIR)/libmlx.dylib
    MLX_LINK  := -L$(MLX_DIR) -lmlx -framework Metal -framework MetalKit \
                 -framework AppKit -Wl,-rpath,@executable_path
    MLX_TOOL  := swiftc
    DYLIB     := libmlx.dylib
else
    PLATFORM  := linux
    MLX_DIR   := $(MLX_ROOT)/minilibx-linux
    MLX_LIB   := $(MLX_DIR)/libmlx.a
    MLX_LINK  := -L$(MLX_DIR) -lmlx -lXext -lX11
    MLX_TOOL  := $(CC)
    DYLIB     :=
endif

MLX_LOG     := $(MLX_ROOT)/build.log
CPPFLAGS    := -I$(INC_DIR) -I$(INC_DIR)/$(PLATFORM) -I$(LIBFT_DIR) \
               -I$(MLX_DIR)
LDLIBS      := -L$(LIBFT_DIR) -lft $(MLX_LINK) -lm

# ---------------------------------------------------------------------------
# Sources. SRCS_COMMON is shared by the mandatory and bonus builds.
# SRCS_MAND / SRCS_BONUS hold the files that differ between the two: when a
# mandatory file needs a bonus variant, add "<name>_bonus.c" to SRCS_BONUS
# and move the mandatory one from SRCS_COMMON to SRCS_MAND.
# ---------------------------------------------------------------------------
SRCS_COMMON := main.c error.c \
               parse/parse_file.c parse/parse_lines.c parse/parse_scene.c \
               parse/parse_element.c parse/parse_color.c parse/parse_map.c \
               parse/map_chars.c parse/validate_map.c parse/parse_utils.c \
               parse/parse_xpm.c parse/init_player.c\
               mlx/mlx_setup.c mlx/textures.c mlx/hooks.c mlx/render.c \
               mlx/dda.c mlx/draw_column.c mlx/raycast.c mlx/move_player.c\
               mlx/platform_$(PLATFORM).c mlx/draw_texture.c texture_utils.c
SRCS_MAND   :=
SRCS_BONUS  :=

# "make bonus" links the bonus object list; a stamp file records which mode
# produced the current binary so that switching mode forces a relink while
# repeating the same mode does not.
ifeq ($(MAKECMDGOALS),bonus)
    MODE := bonus
    SRCS := $(SRCS_COMMON) $(SRCS_BONUS)
else
    MODE := mandatory
    SRCS := $(SRCS_COMMON) $(SRCS_MAND)
endif

OBJS        := $(addprefix $(OBJ_DIR)/,$(SRCS:.c=.o))
DEPS        := $(OBJS:.o=.d)
MODE_STAMP  := $(OBJ_DIR)/.mode_$(MODE)

# ---------------------------------------------------------------------------
# Rules
# ---------------------------------------------------------------------------
all: $(NAME)

bonus: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX_LIB) $(DYLIB) $(MODE_STAMP)
	$(CC) $(CFLAGS) $(OBJS) $(LDLIBS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -MMD -MP -c $< -o $@

$(MODE_STAMP):
	@mkdir -p $(OBJ_DIR)
	@rm -f $(OBJ_DIR)/.mode_*
	@touch $@

$(LIBFT): $(wildcard $(LIBFT_DIR)/*.c) $(LIBFT_DIR)/libft.h
	$(MAKE) -C $(LIBFT_DIR) --no-print-directory

# The MiniLibX build output goes to $(MLX_LOG) (with the toolchain version
# on top) instead of the terminal. minilibx-linux also builds a small test
# program that needs libbsd; the library itself is what matters, so only
# its presence is checked.
$(MLX_LIB):
	@echo "building MiniLibX ($(PLATFORM)) in $(MLX_DIR), log: $(MLX_LOG)"
	@($(MLX_TOOL) --version; sw_vers 2>/dev/null; uname -m) > $(MLX_LOG) 2>&1
	@$(MAKE) -C $(MLX_DIR) --no-print-directory >> $(MLX_LOG) 2>&1 || true
	@test -f $(MLX_LIB) || (echo "MiniLibX build failed, see $(MLX_LOG):"; \
		tail -n 15 $(MLX_LOG); exit 1)

libmlx.dylib: $(MLX_LIB)
	cp $(MLX_LIB) $@

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) --no-print-directory clean

fclean: clean
	rm -f $(NAME) $(LIBFT) libmlx.dylib

# MiniLibX is left alone by clean/fclean (rebuilding it is slow on macOS);
# mlxclean runs its own clean rule. The sources themselves are tracked and
# are never removed.
mlxclean:
	@$(MAKE) -C $(MLX_DIR) --no-print-directory clean || true
	rm -f $(MLX_LOG)

re: fclean all

-include $(DEPS)

.PHONY: all bonus clean fclean mlxclean re
