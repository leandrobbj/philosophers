# Philosophers &nbsp;![language](https://img.shields.io/badge/language-444444?logo=c&labelColor=555555) ![makefile](https://img.shields.io/badge/make-444444?logo=monster&logoColor=goldenrod&labelColor=555555) ![42](https://img.shields.io/badge/school-444444?logo=42&logoColor=black&labelColor=777777&link=https%3A%2F%2Fwww.42lisboa.com%2Fpt%2F)

*This project has been created as part of the 42 curriculum by lbraga.*

**Philosophers** s a practical implementation of the classic *"Dining Philosophers"* problem, designed to explore the fundamentals of concurrent programming. The project involves managing multiple threads, synchronizing shared resources using mutexes, avoiding data races, and preventing deadlocks while keeping track of precise time intervals.

1. [Overview](#overview)
2. [Algorithm](#algorithm)
3. [Data Structure](#data-structure)
4. [Instructions](#instructions)
5. [Resources](#resources)
6. [AI Disclosure](#ai-disclosure)
7. [Final Notes](#final-notes)

## Overview

The simulation consists of a variable number of philosophers sitting around a round table with a large bowl of spaghetti in the middle. There are as many forks as there are philosophers. A philosopher can be in one of three states: eating, sleeping, or thinking.

To eat, a philosopher must pick up both their left and right forks. The challenge is to design an asynchronous system where no philosopher starves, execution remains thread-safe, and status changes are reported in near real-time.

### Input Arguments

All input arguments are validated and processed using a custom `ft_atoi_safe` function, ensuring that no value exceeds standard integer bounds `INT_MAX`. While these maximum constraints can be modified directly in the `philo.h` header file, the program enforces the following rules, definitions, and recommendations:

```bash
./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat]
```

* **Philosophers number**: The total number of philosophers and forks. It must be at least `1`. Exceeding `200` philosophers `PHILOS_MAX 200` is highly discouraged due to hardware thread limitations and operating system overhead.
* **Time Arguments:** These parameters dictate the lifecycle of the simulation, must be at least `1`, and are strictly specified in **milliseconds**. 
  * *`time_to_die`*: If a philosopher doesn't start eating within this timeframe from the start of the simulation or their last meal, they die.
  * *`time_to_eat`*: The time it takes for a philosopher to eat while holding both forks.
  * *`time_to_sleep`*: The time spent sleeping.
  * *Note on Time Limits*: The maximum duration for any time argument is currently capped at one minute `TIME_MAX 60000LL` in the header. Testing with larger values such as hours or days is not recommended, as the simulation would take too long to conclude.
* **Meals number** *(Optional)*: If this argument is not provided, the simulation runs indefinitely until a philosopher dies. If specified, it allows the simulation to terminate safely once everyone has eaten the required amount, up to a maximum defined by `MEALS_MAX 10000`.

## Algorithm

The project is structured around a decentralized execution model where each philosopher runs on an independent thread, monitored continuously by a dedicated oversight thread.

### Threading Logic

* **Philosopher Threads**: Each philosopher acts as an independent entity. To break symmetry and prevent instant deadlocks where everyone attempts to grab a fork at the exact same fraction of a second, an `EVEN_DELAY` (1ms) is introduced for even philosophers at startup. Furthermore, fork acquisition is asymmetrical: odd philosophers pick up their even fork first, while even philosophers pick up their odd fork first.

* **The Monitor Thread**: A detached supervisor thread loops constantly at a sub-millisecond interval `MONITOR_DELAY`, checking whether any philosopher has exceeded their `die_time` or if the maximum meal requirement has been satisfied.

### Mutex Synchronization

* **Fork Mutexes:** Fork that ensure no two philosophers grab the same fork at the same time. To strictly avoid deadlocks, philosophers alternate the ordering of their resource locks based on their ID parity.

* **Meal Mutex:** (meal_mtx): Protects the read/write operations of state-critical variables like `last_meal` and individual meal counters.

* **Run Mutex:** Guards the global state flag `running`, allowing all threads to instantly know when the simulation must stop.

* **Print Mutex:** Prevents interleaved output messages, ensuring all terminal status changes are clean, sequential, and stop immediately upon death.

## Data Structure

The synchronization model relies on two main structures: a global context structure (`t_data`) and an individual state structure for each philosopher (`t_philo`).

#### 1. Global Context (`t_data`)
Stores the simulation configuration parameters, arrays for threads, and global synchronization primitives.
```c
typedef struct s_data
{
    int             philos_num;  // Total number of philosophers/forks
    int             meals_num;   // Target number of meals per philo (optional)
    long long       die_time;    // Time-to-die threshold (in ms)
    long long       eat_time;    // Duration of eating phase (in ms)
    long long       slp_time;    // Duration of sleeping phase (in ms)
    long long       start_time;  // Timestamp of when the simulation started
    int             running;     // Global simulation flag (1 = active, 0 = stopped)
    pthread_mutex_t run_mtx;     // Protects read/write operations of the 'running' flag
    pthread_mutex_t print_mtx;   // Synchronizes terminal output to prevent interleaved text
    pthread_mutex_t *meals_mtx;  // Array of mutexes protecting individual meal counters
    pthread_mutex_t *forks_mtx;  // Array of mutexes acting as forks
    pthread_t       *threads;    // Array of philosopher thread identifiers
    t_philo         *philos;     // Array of individual philosopher structs
}   t_data;
```
#### 1. Philosopher State (`t_philo`)
Represents each thread's individual attributes, keeping pointers to its assigned resources and the shared global data.
```c
typedef struct s_philo
{
    struct s_data   *data;       // Pointer back to the global context
    int             id;          // Unique identifier (1-indexed)
    int             meals;       // Remaining meals to eat before fulfilling target
    long long       last_meal;   // Timestamp of the philosopher's last meal
    pthread_mutex_t *meal_mtx;   // Pointer to this philosopher's specific meal mutex
    pthread_mutex_t *fork_one;   // First fork to acquire (asymmetrical assignment)
    pthread_mutex_t *fork_two;   // Second fork to acquire (asymmetrical assignment)
}   t_philo;
```

## Instructions

To build the program, you need `cc`, `make` and standard thread libraries installed.

1. Clone the repository:
	```bash
	git clone https://github.com/leandrobbj/philosophers.git && cd philosophers
	```

2. Build the program:
	```bash
	make
	```

3. Run it:
	```bash
	./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat]
	```
4.	Example:
	```bash
	./philo 5 800 200 200
	```

### Make Targets

* `make` builds `philo`.
* `make clean` removes object files.
* `make fclean` removes object files and `philo`.
* `make re` runs `fclean` followed by `make`.

## Resources

* [POSIX Threads Programming](https://www.man7.org/linux/man-pages/man7/pthreads.7.html) - Linux manual pages on thread management and scheduling.
* [pthread_mutex_init(3)](https://linux.die.net/man/3/pthread_mutex_init) - Official specifications for mutex creation and resource locks.
* [gettimeofday(2)](https://man7.org/linux/man-pages/man2/gettimeofday.2.html) - Linux manual page for high-resolution epoch time stamping.

## AI Disclosure

In accordance with the 42 curriculum guidelines, AI tools were utilized during the architecture phase to assist in interpreting the nuances of concurrency, analyzing mutex distribution strategies, refining high-resolution time tracking mechanisms, testing routines to detect edge-case deadlocks, data races, and helped format this structural documentation.

## Final Notes

Working on the Philosophers project was a great way to learn how computers handle multiple tasks at the same time instead of just doing things one by one. It help me to think about how programs share memory and keep accurate track of time. Figuring out how to make the philosophers sleep precisely and share the forks without clashing or slowing down taught me a lot about the hidden challenges of code efficiency.