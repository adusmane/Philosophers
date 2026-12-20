# Philosophers

A C implementation of the Dining Philosophers concurrency problem. The program models philosophers as POSIX threads and uses mutexes to coordinate access to shared forks and console output.

## Requirements

- GCC or another C compiler compatible with the project Makefile
- POSIX threads (`pthread`)
- GNU Make

## Build

```sh
make
```

This creates the `philo` executable in the project root.

## Run

```sh
./philo number_of_philosophers time_to_die_ms time_to_eat_ms time_to_sleep_ms [meals_per_philosopher]
```

The optional final argument sets a meal limit. The current argument validation accepts up to 200 philosophers and requires each time value to be at least 60 milliseconds.

For example:

```sh
./philo 4 800 200 200 5
```

## Clean

```sh
make clean
make fclean
```

`make clean` removes object files. `make fclean` also removes the executable.

## Project Layout

- `header/philo.h` - shared types, constants, and function declarations
- `mainfiles/` - argument parsing, initialization, timing, synchronization, and simulation logic
- `makefile` - build and cleanup targets