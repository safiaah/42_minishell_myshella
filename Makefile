NAME    = minishell

GREEN   = \033[1;32m
CYAN    = \033[1;36m
YELLOW  = \033[1;33m
PINK    = \033[1;35m
BLUE    = \033[1;34m
RED     = \033[1;31m
WHITE   = \033[1;37m
RESET   = \033[0m

CC      = cc
CFLAGS  = -Wall -Wextra -Werror

READLINE_LIB    = -lreadline

LIBFT   = ./libft/libft.a
SRC_DIR = src/
OBJ_DIR = obj/
INC     = include/

SRC_FILES   = main.c \
              env/env.c \
              env/env_utils.c \
              env/env_cleanup.c \
              signals/signals.c \
              signals/signals_setup.c \
              lexer/lexer.c \
              lexer/lexer_utils.c \
              lexer/lexer_ops.c \
              lexer/token.c \
              parser/parser.c \
              parser/parser_utils.c \
              parser/ast.c \
              parser/ast_utils.c \
              expander/expander.c \
              expander/expander_ops.c \
              expander/expander_tilde.c \
              expander/expander_build.c \
              expander/expander_utils.c \
              expander/expander_measure.c \
              expander/quote_remover.c \
              executor/executor.c \
              executor/executor_pipe.c \
              executor/executor_utils.c \
              executor/redirections.c \
              executor/path.c \
              executor/builtins.c \
              executor/builtins_echo.c \
              executor/builtins_pwd.c \
              executor/builtins_cd.c \
              executor/builtins_exit.c \
              executor/builtins_env.c \
              executor/builtins_export.c \
              executor/builtins_unset.c \
              executor/heredoc.c \
              executor/heredoc_utils.c

SRCS        = $(addprefix $(SRC_DIR), $(SRC_FILES))
OBJS        = $(SRCS:$(SRC_DIR)%.c=$(OBJ_DIR)%.o)

all:        $(LIBFT) $(NAME)

$(LIBFT):
			@echo "$(YELLOW)Building libft...$(RESET)"
	@make -s -C ./libft

$(NAME):    $(OBJS) $(LIBFT)
	@echo "$(GREEN)Linking $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) -I $(INC) $(READLINE_INC) -o $(NAME) $(OBJS) $(LIBFT) $(READLINE_LIB)
	@echo "$(GREEN)$(NAME) ready!$(RESET)"
	@echo ""
	@echo "$(CYAN)                                  /\\_/\\ $(RESET)"
	@echo "$(CYAN)                                 ( $(GREEN)o.o$(CYAN) ) $(RESET)"
	@echo "$(CYAN)                       __  __ __  > ^ <____   _    _  _____  _      _         _$(RESET)"
	@echo "$(CYAN)                      |  \\/  |\\ \\ / / / ___| | |  | || ____|| |    | |       / \\ $(RESET)"
	@echo "$(CYAN)                      | |\\/| | \\ V /  \\___ \\ | |__| ||  _|  | |    | |      / _ \\ $(RESET)"
	@echo "$(CYAN)                      | |  | |  | |    ___) ||  __  || |___ | |___ | |___  / ___ \\ $(RESET)"
	@echo "$(CYAN)                      |_|  |_|  |_|   |____/ |_|  |_||_____||_____||_____|/_/   \\_\\ $(RESET)"
	@echo ""
	@echo "$(PINK)                           __  ___  ___     ___    ____        ___    __  __$(RESET)"
	@echo "$(PINK)                          /  |/  / / _ |   / _ \\  / __/       / _ )   \\ \\/ /$(RESET)"
	@echo "$(BLUE)                         / /|_/ / / __ |  / // / / _/        / _  |    \\  / $(RESET)"
	@echo "$(BLUE)                        /_/  /_/ /_/ |_| /____/ /___/       /____/     /_/ $(RESET)"
	@echo ""
	@echo "         $(PINK) ____ ____ ____ ____ ____ ____ ____ ____ $(RESET)  $(WHITE)____$(RESET)   $(BLUE)____ ____ ____ ____ ____ ____ ____ ____ $(RESET)"
	@echo "         $(PINK)||s |||a |||o |||u |||r |||a |||g |||h ||$(RESET) $(WHITE)||& ||$(RESET) $(BLUE)||z |||a |||a |||z |||a |||r |||k |||a ||$(RESET)"
	@echo "         $(PINK)||__|||__|||__|||__|||__|||__|||__|||__||$(RESET) $(WHITE)||__||$(RESET) $(BLUE)||__|||__|||__|||__|||__|||__|||__|||__||$(RESET)"
	@echo "         $(PINK)|/__\\|/__\\|/__\\|/__\\|/__\\|/__\\|/__\\|/__\\|$(RESET) $(WHITE)|/__\\|$(RESET) $(BLUE)|/__\\|/__\\|/__\\|/__\\|/__\\|/__\\|/__\\|/__\\|$(RESET)"

$(OBJ_DIR)%.o:  $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	@echo "$(CYAN)Compiling $<...$(RESET)"
	@$(CC) $(CFLAGS) -I $(INC) $(READLINE_INC) -c $< -o $@

clean:
	@echo "$(YELLOW)Cleaning object files...$(RESET)"
	@rm -rf $(OBJ_DIR)
	@make -s clean -C ./libft
	@echo "$(YELLOW)Object files cleaned.$(RESET)"

fclean:     clean
	@echo "$(YELLOW)Cleaning executable...$(RESET)"
	@rm -f $(NAME)
	@rm -f $(LIBFT)
	@echo "$(YELLOW)Executable cleaned.$(RESET)"

re:         fclean all

.PHONY:     all clean fclean re