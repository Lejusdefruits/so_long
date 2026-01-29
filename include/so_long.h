/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: juu <juu@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 10:31:01 by jubrouss          #+#    #+#             */
/*   Updated: 2026/01/13 06:18:17 by juu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft.h"
# include "get_next_line.h"
# include <mlx.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>
# include <sys/time.h>
# include <limits.h>

# define ASSETS_DIR "assets/"
# define MAPS_DIR "assets/maps/"
# define MAP_BACKUP_DIR "assets/map_backups/"
# define SPRITES_DIR "assets/sprites/"

# define IDLE_UP 6
# define IDLE_RIGHT 0
# define IDLE_DOWN 18
# define IDLE_LEFT 12
# define RUN_UP 30
# define RUN_RIGHT 24
# define RUN_DOWN 42
# define RUN_LEFT 36

# define KEY_ENTER 65293
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_UP 65362
# define KEY_DOWN 65364
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_SPACE 32
# define KEY_P 112
# define KEY_G 103
# define KEY_HIDE_JOKOND 106

# define KEY_UP_IDX 0
# define KEY_DOWN_IDX 1
# define KEY_LEFT_IDX 2
# define KEY_RIGHT_IDX 3
# define KEY_ENTER_IDX 4
# define KEY_P_IDX 5
# define NUM_KEYS 6

# define FRAME_WIDTH 48
# define FRAME_HEIGHT 96
# define SPRITE_WIDTH 1152
# define SPRITE_HEIGHT 192
# define FRAME_COUNT 48
# define NB_FRAME 6
# define GAME_OVER_BLUR_SCALE 6
# define DIALOG_CHAR_DELAY 35
# define DIALOG_TEXT_MAX 128
# define DIALOG_TEXT_OFFSET_X 12
# define DIALOG_TEXT_OFFSET_Y 30
# define DIALOG_NAME_OFFSET_Y 12
# define DIALOG_BOX_OFFSET_X -16
# define NPC_DIALOG_BOX_OFFSET_Y 6
# define DIALOG_BOX_COUNT 6
# define DIALOG_CHAR_WIDTH 7
# define DAY_NIGHT_CYCLE_MS 60000
# define DAY_NIGHT_HOLD_MS 24000
# define DAY_BRIGHTNESS 255
# define NIGHT_BRIGHTNESS 60
# define LAMP_GLOW_ALPHA 110
# define PLAYER_DIALOG_BOX_OFFSET_Y 8
# define PLAYER_DIALOG_TEXT_OFFSET_X 30
# define PLAYER_DIALOG_TEXT_OFFSET_Y 35
# define DIALOG_CHOICE_GAP 30
# define INTEL_NPC_NAME "pnj_19"

typedef struct s_point
{
	int	x;
	int	y;
}	t_point;

typedef struct s_rect
{
	int	x;
	int	y;
	int	width;
	int	height;
}	t_rect;

typedef struct s_bounds
{
	int	start_x;
	int	start_y;
	int	end_x;
	int	end_y;
}	t_bounds;

typedef struct s_lamp_glow
{
	t_point	tile;
	int		layer;
	int		is_right;
}	t_lamp_glow;

typedef struct s_blend
{
	int	alpha;
	int	inv;
	int	transparent;
}	t_blend;

typedef struct s_blur_ctx
{
	unsigned int	*src;
	unsigned int	*dst;
	int				src_stride;
	int				dst_stride;
	int				scale;
	t_point			limit;
}	t_blur_ctx;

typedef struct s_blur_sum
{
	int	sum[3];
	int	count;
}	t_blur_sum;

typedef struct s_bfs_state
{
	t_point	*queue;
	int		*visited;
	int		head;
	int		tail;
	int		found_collect;
	int		found_exit;
}	t_bfs_state;

typedef struct s_path_buf
{
	int	size;
	int	width;
	int	height;
	int	stamp;
	int	head;
	int	tail;
	int	*queue;
	int	*prev;
	int	*visited;
}	t_path_buf;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_entity
{
	char	*name;
	t_point	pos;
	float	speed;
	t_img	spritesheet;
	int		width;
	int		height;
	t_img	*frames;
	int		visible;
	int		animated;
	long	last_turn_time;
	long	last_move_time;
	int		facing_dir;
	int		layer;
	int		up_layer;
	int		colls;
	int		current_frame;
	int		frame_counter;
	int		total_frames;
	int		dialog_visits;
}	t_entity;

typedef struct s_dialog
{
	int			active;
	char		**lines;
	int			line_idx;
	int			char_idx;
	int			choice_idx;
	long		last_tick;
	t_entity	*source;
}	t_dialog;

typedef struct s_dialog_choice
{
	char	left[DIALOG_TEXT_MAX];
	char	right[DIALOG_TEXT_MAX];
	char	left_resp[DIALOG_TEXT_MAX];
	char	right_resp[DIALOG_TEXT_MAX];
}	t_dialog_choice;

typedef struct s_dialog_find
{
	int	i;
	int	match_idx;
	int	prefer_tagged;
	int	tagged;
}	t_dialog_find;

typedef struct s_map
{
	char		*map_path;
	char		**map_grid;
	char		**actions;
	t_entity	**entity;
	int			nb_entity;
	int			nb_layers;
	int			width;
	int			height;
	t_point		spawn_point;
	t_point		exit;
	t_point		*collectibles;
}	t_map;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_map		*map;
	t_entity	*player;
	t_img		canvas;
	t_img		blur;
	t_img		dialog_boxes[DIALOG_BOX_COUNT];
	t_img		player_dialog_box;
	t_img		lamp_glow_l;
	t_img		lamp_glow_r;
	t_img		layers[6];
	int			layers_loaded;
	int			win_width;
	int			win_height;
	int			is_paused;
	int			current_level;
	int			score;
	int			frame_count;
	long		last_frame_time;
	int			fps;
	int			keys[NUM_KEYS];
	t_point		mouse;
	int			mouse_buttons[5];
	int			screen_x;
	int			screen_y;
	int			jokond_hidden;
	int			badge_rumor_heard;
	int			badge_collected;
	int			pending_respawn;
	long		door_swap_until;
	t_map		*door_swap_map;
	t_entity	*door_swap_from;
	t_entity	*door_swap_to;
	int			player_costume_on;
	int			dressing_pending;
	int			nox_badge_fail;
	int			show_game_over;
	int			blur_ready;
	int			pause_ready;
	int			day_night_factor;
	t_entity	*game_over_entity;
	t_dialog	dialog;
	int			movement_locked;
	t_entity	*chasing_guard;
	t_img		pause_overlay;
}	t_game;

typedef struct s_path_ctx
{
	t_game		*game;
	t_entity	*entity;
	t_point		ref_off;
	t_point		tile_off;
	t_point		goal_tile;
	int			start_idx;
	int			goal_idx;
	int			target_idx;
	int			best_idx;
	int			best_dist;
}	t_path_ctx;

typedef struct s_sprite
{
	t_img	*frames;
	int		frame_count;
	int		current_frame;
	int		frame_delay;
	int		current_layer;
	long	last_update;
	int		loop;
}	t_sprite;

typedef struct s_game_data
{
	t_game		*game;
	t_entity	*player;
}	t_game_data;

/* init.c */
int			__init__(t_game *game, t_entity *player, char *map_name,
				int base_layer);
int			init_game(t_game *game, char *map_name);

/* init_map.c */
int			init_map(t_game *game);
int			read_file(char *path, char ***grid, int *height, int *width);
int			get_file_height(char *path);
void		free_grid(char ***grid, int i);

/* init_entity.c */
int			init_entity_base(t_game *game, t_entity *entity, char *name,
				t_point spawn);
int			init_all_entity(t_game *game, t_entity *player, int base_layer);
int			load_entities(t_game *game);
int			save_entities(t_game *game);
int			set_entity_visibility(t_game *game, const char *name, int visible);

/* entity_sprite.c */
int			set_entity_sprite(t_game *game, t_entity *entity,
				const char *name);

/* hooks.c */
int			key_press(int keycode, t_game *game);
int			key_release(int keycode, t_game *game);
int			close_window(t_game *game);

/* movement.c */
void		move_player(t_entity *player, t_game *game);
void		get_new_pos(t_game *game, int *new_x, int *new_y, int speed);

/* collision.c */
int			collide(t_game *game, t_entity *player, int new_x, int new_y);
int			bridge(t_entity *player, int new_x, int new_y);

/* collision utils */
int			rects_intersect(t_rect a, t_rect b);

/* guards / lasers */
int			is_guard(const char *name);
int			guard_detects_player(t_game *game, t_entity *guard, t_rect feet);
int			is_laser(const char *name);
int			is_laser_off(const char *name);
int			laser_detects_player(t_entity *laser, t_rect feet);
int			entities_collide(t_game *game, t_rect feet);
t_entity	*find_laser_pair(t_game *game, t_entity *entity);
void		update_lasers(t_game *game, long now);

/* animation.c */
void		update_player_direction(t_entity *player, t_game *game);
void		animate_entities(t_game *game);
void		wander_entity(t_game *game, t_entity *entity, long now);
int			can_walk(t_game *game, t_entity *entity, int nx, int ny);

/* game_loop.c */
int			game_loop(void *param);

/* dialog.c */
int			update_dialog(t_game *game, t_entity *player);
void		reset_dialog(t_game *game);
int			dialog_open(t_game *game, t_entity *source, char **lines);
char		**load_dialog_lines(t_game *game, const char *name, int visit);
t_entity	*find_dialog_target(t_game *game, t_entity *player);
const char	*dialog_line_text(const char *line, int *is_player);
const char	*dialog_line_strip_name(const char *line, char *name);
int			dialog_line_name(const char *line, char *name);
int			dialog_choice_prefix_len(const char *line);
int			dialog_choice_parse(const char *line, t_dialog_choice *choice);
int			dialog_choice_split(const char *line, char *left, char *right);
void		dialog_apply_choice(t_game *game, const char *option,
				const char *response);
int			dialog_handle_choice(t_game *game);
int			dialog_lock_entity(t_game *game, t_entity *entity);
int			dialog_should_redirect(t_game *game, const char *name);
char		**dialog_build_redirect(char **lines);
void		dialog_update_badge_rumor(t_game *game, const char *response);

/* actions.c */
char		*actions(t_game *game, t_entity *player, t_point player_pos);
int			update_ber(t_game *game, t_entity *player, char *path);
int			write_file(char *path, char *txt);

/* utils.c */
t_point		point_new(int x, int y);
t_rect		rect_new(int x, int y, int w, int h);
int			in_bounds(int x, int y, int width, int height);
int			point_in_rect(t_point p, t_rect r);
int			is_in(const char *c1, const char *c2);
int			path_next_dir(t_game *game, t_entity *entity,
				t_point goal_px, int *out_dir);

/* utils_img.c */
void		put_pixel_to_img(t_img *img, int x, int y, int color);
int			get_pixel_color(t_img *img, int x, int y);
int			create_new_img(t_game *game, int width, int height, t_img *img);
int			load_xpm_to_img(void *mlx, char *filename, t_img *img);

/* utils_file.c */
char		*get_xpm_path(const char *dir, char *name);
char		*build_map_path(const char *map_name);
int			count_xpm_files(const char *dir_path);

/* utils_mem.c */
void		free_split_array(char **arr);
void		cleanup_game(t_game *game, t_entity *player);
void		free_map(t_game *game, t_map *map);
void		destroy_layers(t_game *game);
void		free_entities(t_game *game, t_map *map);

/* map_manager.c */
void		update_layer_map1(t_entity *player);
int			change_map(t_game *game, t_entity *player, char *map_name,
				int base_layer);
int			restore_maps_from_backup(void);
int			perform_respawn(t_game *game);
void		schedule_respawn(t_game *game);
void		show_game_over_overlay(t_game *game);
void		hide_game_over_overlay(t_game *game);
void		render_game_over_overlay(t_game *game, t_img *dst);
void		destroy_game_over_overlay(t_game *game);
void		update_guard_chase(t_game *game, long now);

/* map.c */
int			get_map_data(t_game *game);
int			parse_map(t_game *game);

/* map_bfs.c */
int			check_path(t_game *game, int collectible_count);

/* render.c */
int			render(t_game *game, t_entity *player);
void		render_game_over_frame(t_game *game);
void		render_pause_frame(t_game *game);
void		draw_dialog_box(t_game *game);
t_point		dialog_box_pos(t_game *game, t_entity *src, t_img *box, int below);
int			dialog_prepare_box(t_game *game, int is_player,
				t_entity **src, t_img **box);
void		dialog_offset_text_pos(t_point *pos, int is_player);
void		update_camera(t_game *game, t_entity *player);
void		render_entities(t_game *game, int cam_x, int cam_y);
void		display_game_info(t_game *game, t_entity *player);
void		render_dialog_choice(t_game *game, char *line);
void		render_dialog(t_game *game);
void		apply_day_night_filter(t_game *game, t_img *img);
void		render_lamp_glows(t_game *game, int layer);

/* blur.c */
int			blur_img_downscale(t_img *src, t_img *dst, int scale);

/* get_frames.c */
int			get_frames(t_game *game, t_entity *entity);

/* frame_utils.c */
int			validate_sprite(t_entity *entity, int *cols, int *rows,
				int *frame_count);
int			entity_frame_width(t_entity *entity);
int			entity_frame_height(t_entity *entity);
t_img		*alloc_frames(int count);
void		copy_pixel_data(t_entity *entity, t_img *frame, t_point start);
int			fill_frame(t_game *game, t_entity *entity,
				t_img *frame, t_point start);
void		free_frames(t_game *game, t_img *frames, int frame_count);

/* load_layers.c */
int			load_layers(t_game *game);

/* put_image_transparent.c */
void		put_img_to_img_transparent(t_img *dst, t_img *src, t_point pos,
				int transparent_color);
void		put_img_to_img_alpha(t_img *dst, t_img *src, t_point pos,
				int alpha);
void		fill_img_color(t_img *img, int color);

#endif
