#ifndef CODE_H
#define CODE_H

#include "libft.h"
#include "get_next_line.h"
#include <string.h>
#include <strings.h>
#include <math.h>

typedef struct s_code
{
	char	*file;
	int		current;
	int		code;
	int		fd;
	char	*line;
} t_code;

#endif