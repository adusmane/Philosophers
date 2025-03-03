#Variables:

#NAME = philo: The name of the final executable will be philo.
#CC = gcc: The compiler to use is gcc (GNU Compiler Collection).
#C#FLAGS = -Wall -Wextra -Werror -pthread -g warnings, error
#handling, threading, and debugging symbols.
#RM = rm -f: Command to remove files forcefully.
#AR = ar rcs: Command to create a static library (not used here directly).
#MK = mkdir -p: Command to create directories (if they don’t exist).
#YELLOW = \033[0;33m, RED = \033[1;31m, RESET = \033[0m: ANSI escape codes for 
#colored text output in the terminal.

#Directories and Source Files:
#INCDIR = header: Directory for header files.
#SRCDIR = mainfiles: Directory containing source files.
#SRC = initializ.c parsg.c utilsfrprg.c main.c checkings.c otherutilsfrprg.c: 

#List of #source files.
#VPATH = $(SRCDIR): Specifies where to search for source files.
#Object File and Compilation:
#OBJDIR = bin: Directory to store object files.
#OBJ = $(addprefix $(OBJDIR)/, $(SRC:.c=.o)): Creates a list of object files 
#corresponding to the source files.

#Targets:
#$(OBJDIR)/%.o: %.c: Compiles .c files into .o object files.
#all: $(NAME): Default target, compiles the executable philo.
#${NAME}: $(OBJDIR) $(OBJ): Creates the final executable by linking object files.
#run: all: Runs the compiled program philo.
#clean: Removes object files and the object directory.
#fclean: clean: Cleans and removes the final executable.
#re: fclean all: Cleans everything and recompiles the project.

#Phony Targets:
#.PHONY: all clean fclean re libft: These are "phony" targets, meaning they are not 
#actual files, but just labels for specific actions.

#Summary:
#The Makefile automates the process of compiling, cleaning, and running a C 
#project. It #defines how to compile source files into object files, link them 
#into an executable, ##and provide cleanup operations. The colors defined by #
#YELLOW and RESET are used for #colored output during compilation and cleaning 
#to make the process visually clearer.

NAME = philo

CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread -g
RM = rm -f
AR = ar rcs
MK = mkdir -p

YELLOW	=	\033[0;33m
RED		=	\033[1;31m
RESET 	= 	\033[0m

INCDIR = header

SRCDIR	=	mainfiles
SRC		= 	initializ.c parsg.c utilsfrprg.c main.c checkings.c otherutilsfrprg.c
VPATH	=	$(SRCDIR)

OBJDIR  =   bin
OBJ 	= 	$(addprefix $(OBJDIR)/, $(SRC:.c=.o))

$(OBJDIR)/%.o:	%.c
	@$(CC) $(CFLAGS) -I$(INCDIR) -I. -c $< -o $@
	
all:	$(NAME)
	
${NAME}:	$(OBJDIR) $(OBJ)
	@$(CC) $(CFLAGS) -I$(INCDIR) -o $(NAME) $(OBJ) 
	@echo "$(NAME)$(YELLOW) compiled .$(RESET)"

$(OBJDIR):
	@$(MK) $(OBJDIR)

run:	all
	@./$(NAMES)
	
clean:
	@$(RM) $(OBJ)
	@$(RM)r $(OBJDIR)
	
fclean:	clean	
	@$(RM) $(NAME)
	@echo "$(NAME)$(YELLOW) object files executable removed .$(RESET)"

re:	fclean all

.PHONY: re

.PHONY:	all clean fclean re libft
