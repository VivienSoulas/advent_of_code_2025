#include "code.h"

void ft_exit(t_code *CODE)
{
	close(CODE->fd);
	free(CODE->file);
	free(CODE);
}

void error(int index)
{
	printf("Error: ");
	if (index == 1)
	{
		printf("Malloc failled\n");
		return ;
	}
	if (index == 2)
	{
		printf("open failled\n");
		return ;
	}
	if (index == 3)
	{
		printf("not enought arguments\n");
		return ;
	}
}

int	ft_initiate(t_code *CODE, char *av)
{
	CODE->current = 50;
	CODE->file = malloc(sizeof(char) * ft_strlen(av) + 1);
	if (CODE->file == NULL)
		return (error(1), 1);
	ft_strlcpy(CODE->file, av, ft_strlen(av) + 1);
	CODE->fd = open(CODE->file, O_RDONLY);
	if (CODE->fd < 0)
		return (error(2), 1);
	return (0);
}

void	ft_code_solve(t_code *CODE)
{
	int		rotation;
	int		total;

	if (CODE->line[0] == 'R')
		rotation = ft_atoi(CODE->line + 1);
	else
	{
		rotation = ft_atoi(CODE->line + 1);
		rotation *= -1;
	}

	// if (rotation > 100)
	// 	CODE->code += rotation % 100;
	// else if (rotation < -100)
	// 	CODE->code += - (rotation % 100);

	total = CODE->current + rotation;
	if (total % 100 == 0)
		CODE->code++;

	if ((total - CODE->current) % 100 > (CODE->current - total) % 100)
		CODE->code++;
		
	CODE->current = ((total % 100) + 100) % 100;
}

int main(int ac, char **av)
{
	t_code	*CODE;
	int		result;

	if (ac != 2)
		return (error(3), 1);

	CODE = ft_calloc(1, sizeof(t_code));
	if (CODE == NULL)
		return (error(1), 1);
	
	if (ft_initiate(CODE, av[1]) == 1)
		return (1);

	CODE->line = get_next_line(CODE->fd);
	while (CODE->line != NULL)
	{
		ft_code_solve(CODE);
		free(CODE->line);
		CODE->line = get_next_line(CODE->fd);
	}

	result = CODE->code;
	ft_exit(CODE);
	printf("result is %d\n", result);
	return (0);
}
