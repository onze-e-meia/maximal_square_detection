#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#include <string.h>

typedef struct	s_header {
	size_t	rows;
	char	empty;
	char	obstacle;
	char	full;
	size_t	cols;
}				t_header;

typedef struct	s_square {
	char	**map;
	size_t	found_max_w;
	size_t	check_max_w;
	size_t	check_max_h;
	size_t	counter;
	size_t	*freq_based;
	size_t	row;
	size_t	col;
}				t_square;

ssize_t	read_row(char **line, size_t *buf_size, FILE *file) {
	ssize_t len = getline(line, buf_size, file);

	if (len <= 0)
		return -1;
	if ((*line)[len - 1] == '\n') {
		(*line)[len - 1] = '\0';
		len--;
	}
	return len;
}

ssize_t parse_line(t_square *sq, size_t index, char *line, size_t len, t_header *h) {
	sq->map[index] = malloc(len + 1);
	if (!sq->map[index]) {
		fprintf(stderr, "malloc failed!\n");
		return -1;
	}

	for (size_t i = 0; i < len; ++i) {
		if (line[i] != h->empty && line[i] != h->obstacle)
			return -1;
		sq->map[index][i] = line[i];
		if (sq->map[index][i] == h->obstacle) {
			sq->freq_based[i] = 0;
			sq->counter = 0;
			continue;
		}
		sq->freq_based[i]++;
		if (sq->freq_based[i] < sq->check_max_h) {
			sq->counter = 0;
			continue;
		}
		sq->counter++;
		if (sq->counter == sq->check_max_w) {
			sq->found_max_w++;
			sq->check_max_w++;
			sq->check_max_h++;
			sq->counter = 0;
			sq->row = index + 1 - sq->found_max_w;
			sq->col = i + 1 - sq->found_max_w;
		}
	}
	sq->map[index][len] = '\0';
	return 0;
}

void free_map(char **map, size_t row) {
	for (size_t i = 0; i < row; ++i )
		free(map[i]);
	free(map);
}

void fill_square(t_square *sq, t_header *h) {
	if (sq->found_max_w == 0) return;

	size_t end_row = sq->row + sq->found_max_w;
	size_t end_col = sq->col + sq->found_max_w;
	for (size_t i = sq->row; i < end_row; i++) {
		for (size_t j = sq->col; j < end_col; j++) {
			sq->map[i][j] = h->full;
		}
	}
	for (size_t i = 0; i < h->rows; i++)
		printf("%s\n", sq->map[i]);
}

int	parse_header(FILE *file, t_header *h) {
	char	new_line;

	if (fscanf(file, "%zd%c%c%c", &h->rows, &h->empty, &h->obstacle, &h->full) != 4)
		return -1;

	if (fscanf(file, "%c", &new_line) != 1 || new_line != '\n')
		return -1;

	if (h->rows == 0 || h->empty == '\n' || h->obstacle == '\n' || h->full == '\n')
		return -1;

	if (h->empty == h->obstacle || h->empty == h->full || h->obstacle == h->full)
		return -1;
	return 0;
}

void	read_map(FILE *file) {
	t_header	h = {-1, 0, 0, 0, -1};

	if (parse_header(file, &h) == -1) {
		fprintf(stderr, "map error\n");
		return;
	}

	char		*line = NULL;
	size_t		buf_size = 0;
	t_square	sq = {NULL, 0, 1, 1, 0, NULL, 0, 0};
	sq.map = malloc(h.rows * sizeof(char *));
	if (!sq.map) {
		fprintf(stderr, "malloc failed!\n");
		return;
	}

	size_t	i = 0;
	int	err = 0;
	for (i = 0; i < h.rows && err == 0; ++i) {
		sq.counter = 0;
		ssize_t len = read_row(&line, &buf_size, file);

		if (err != -1 && len <= 0)
			err = -1;

		if (err != -1 && i == 0) {
			h.cols = len;
			sq.freq_based = calloc(h.cols, sizeof(size_t));
			if (!sq.freq_based)
				err = -1;
		}

		if (err != -1 && (size_t)len != h.cols)
			err = -1;

		if (err != -1 && (err = parse_line(&sq, i, line, len, &h) < 0))
			break;
	}
	if (err == 0)
		fill_square(&sq, &h);
	else
		fprintf(stderr, "map error\n");
	free(line);
	free(sq.freq_based);
	free_map(sq.map, i);
}

int		main(int argc, char *argv[]) {
	if (argc == 1) {
		read_map(stdin);
		return 0;
	};

	for (int i = 1; i < argc; ++i) {
		FILE	*file = fopen(argv[i], "r");
		if (!file) {
			fprintf(stderr, "map error\n");
			continue;
		}
		read_map(file);
		fclose(file);
		if (i < argc - 1)
			fprintf(stdout, "\n");
	}
	return 0;
}
