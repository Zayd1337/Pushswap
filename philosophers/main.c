#include "philo.h"

int	validate_args(int argc, char **argv)
{
	int	i;
	int	j;

	if (argc < 5 || argc > 6)
	{
		printf("Error: Invalid number of arguments\n");
		printf("Usage: ./philo <num_philos> <time_to_die> <time_to_eat> ");
		printf("<time_to_sleep> [meals_required]\n");
		return (0);
	}
	i = 1;
	while (i < argc)
	{
		if (!argv[i][0])
		{
			printf("Error: Empty argument\n");
			return (0);
		}
		j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] < '0' || argv[i][j] > '9')
			{
				printf("Error: Arguments must be positive numbers\n");
				return (0);
			}
			j++;
		}
		if (atoi(argv[i]) <= 0)
		{
			printf("Error: Arguments must be positive numbers\n");
			return (0);
		}
		i++;
	}
	return (1);
}

int	parse_args(t_program *program, int argc, char **argv)
{
	program->philo_count = atoi(argv[1]);
	program->time_to_die = atoi(argv[2]);
	program->time_to_eat = atoi(argv[3]);
	program->time_to_sleep = atoi(argv[4]);
	if (argc == 6)
		program->meals_required = atoi(argv[5]);
	else
		program->meals_required = -1;
	program->dead_flag = 0;
	program->start_time = 0;
	return (1);
}

int	main(int argc, char **argv)
{
	t_program	program;

	if (!validate_args(argc, argv))
		return (1);
	if (!parse_args(&program, argc, argv))
		return (1);
	if (!init_program(&program))
	{
		cleanup_program(&program);
		return (1);
	}
	program.start_time = get_time();
	if (!create_threads(&program))
	{
		cleanup_program(&program);
		return (1);
	}
	join_threads(&program);
	cleanup_program(&program);
	return (0);
}
