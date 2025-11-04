#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>

/* Structures */
typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal;
	int				eating;
	pthread_t		thread;
	pthread_mutex_t	*frk_1;
	pthread_mutex_t	*frk_2;
	struct s_program	*program;
}	t_philo;

typedef struct s_program
{
	int				philo_count;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				meals_required;
	int				dead_flag;
	long			start_time;
	pthread_t		monitor;
	pthread_mutex_t	*forks;
	pthread_mutex_t	write_lk;
	pthread_mutex_t	dead_lk;
	pthread_mutex_t	meal_lk;
	t_philo			*philos;
	int				forks_init;
	int				write_init;
	int				dead_init;
	int				meal_init;
}	t_program;

/* Main functions */
int		validate_args(int argc, char **argv);
int		parse_args(t_program *program, int argc, char **argv);

/* Initialize functions */
int		init_program(t_program *program);
int		init_mutexes(t_program *program);
int		init_philosophers(t_program *program);

/* Thread functions */
int		create_threads(t_program *program);
int		join_threads(t_program *program);
void	*philo_routine(void *arg);
void	*monitor_routine(void *arg);

/* Philosopher actions */
void	philo_eat(t_philo *philo);
void	philo_sleep(t_philo *philo);
void	philo_think(t_philo *philo);
int		take_forks(t_philo *philo);
void	release_forks(t_philo *philo);

/* Check functions */
int		check_death(t_program *program);
int		check_meals_complete(t_program *program);
int		is_simulation_stopped(t_philo *philo);

/* Time functions */
long	get_time(void);
void	precise_sleep(long milliseconds);

/* Print functions */
void	print_status(t_philo *philo, char *status);

/* Cleanup functions */
void	cleanup_program(t_program *program);
void	destroy_mutexes(t_program *program);

#endif
