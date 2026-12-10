NAME := miniRT
DEBUG_NAME := debug_miniRT

MLX_DIR = MacroLibX
MLX_REPO = https://github.com/seekrs/MacroLibX.git
MLX_LIB = $(MLX_DIR)/libmlx.so

LIBFT := src/my_libft/libft.a

OBJ_DIR := obj
DEBUG_OBJ_DIR := obj_debug
INC_DIR := header

SRC := \
	main.c \
	objects.c \
	camera.c \
	math/vector.c \
	math/vector_utils.c \
	math/quaternions.c \
	window/init_window.c \
	window/event_management.c \
	window/handle_keys.c \
	rendering/intersections/sphere.c \
	rendering/intersections/plane.c \
	rendering/intersections/cylinder.c \
	rendering/editor/mode_utils.c \
	rendering/editor/mode_camera.c \
	rendering/editor/mode_move.c \
	rendering/editor/mode_scale.c \
	rendering/editor/mode_rotate.c \
	rendering/supersampling/ssaa.c \
	rendering/supersampling/aa_utils.c \
	parsing/program_setup.c parsing/program_setup_utils.c parsing/parse_line.c \
	parsing/parse_line_utils.c parsing/amb_parse.c \
	parsing/cam_parse.c parsing/light_parse.c \
	parsing/sphere_parse.c parsing/plane_parse.c \
	parsing/cyl_parse.c \
	parsing/number_parsing.c \
	error_handling/errors.c \
	rendering/scene.c \
	rendering/scene_utils.c \
	rendering/scene_utils_ray_color.c \
	rendering/render_scene.c \
	rendering/acceleration/bvh_aabb.c \
	rendering/acceleration/bvh_builds.c \
	rendering/acceleration/bvh_builds_utils.c \
	rendering/acceleration/bvh_hit_aabb.c \
	rendering/acceleration/bvh_hit.c \
	rendering/acceleration/bvh_range.c \

SRC := $(addprefix src/, $(SRC))

OBJ := $(SRC:src/%.c=$(OBJ_DIR)/%.o)
DEBUG_OBJ := $(SRC:src/%.c=$(DEBUG_OBJ_DIR)/%.o)

CC := cc
LDFLAGS := -lm -lSDL2

CFLAGS := -Wall -Wextra -Werror -Wunused-function \
	-I$(INC_DIR) -Isrc/my_libft/headers \

RELEASE_FLAGS := -O3 -march=native

DEBUG_FLAGS := -g -O0 \
				-fno-omit-frame-pointer \
# 				-fsanitize=address,undefined

all: $(NAME)

$(NAME): $(LIBFT) $(MLX_LIB) $(OBJ)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) $(OBJ) \
		$(LIBFT) $(MLX_LIB) \
		-Imlx -I$(MLX_DIR)/includes \
		$(LDFLAGS) -o $(NAME)

debug: $(DEBUG_NAME)

$(DEBUG_NAME): $(LIBFT) $(MLX_LIB) $(DEBUG_OBJ)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(DEBUG_OBJ) \
		$(LIBFT) $(MLX_LIB) \
		-Imlx -I$(MLX_DIR)/includes \
		$(LDFLAGS) \
		-o $(DEBUG_NAME)

$(LIBFT):
	@$(MAKE) bonus -C src/my_libft
	@$(MAKE) clean -C src/my_libft

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) -c $< -o $@

$(DEBUG_OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -c $< -o $@

$(MLX_LIB):
	$(MAKE) -C MacroLibX -j

clean:
	@$(MAKE) clean -C src/my_libft
	@rm -rf $(OBJ_DIR)
	@rm -rf $(DEBUG_OBJ_DIR)
cleanlibX:
	@$(MAKE) fclean -C MacroLibX
fclean: clean clean_libX
	@rm -rf $(NAME)
	@rm -rf $(DEBUG_NAME)
	@$(MAKE) fclean -C src/my_libft

re: fclean all

.PHONY: all clean fclean re clean_libX debug
