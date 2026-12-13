CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -Iinclude
SRC     = $(wildcard src/*.c src/components/*.c)
OBJ     = $(SRC:src/%.c=build/%.o)

# Sous Windows, on force cmd.exe : sinon make prend sh s'il le trouve, ou cmd sinon, et les commandes ne marchent que dans l'un des deux.
ifeq ($(OS),Windows_NT)
    SHELL   = cmd.exe
    EXT     = .exe
    LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm
    MKDIR   = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
    RMDIR   = if exist "$(1)" rmdir /s /q "$(1)"
    RUN     = chcp 65001 >nul && $(subst /,\,$(1))
else
    LDFLAGS = -lraylib -lm
    MKDIR   = mkdir -p $(1)
    RMDIR   = rm -rf $(1)
    RUN     = ./$(1)
endif
TARGET  = build/cardclash$(EXT)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

build/%.o: src/%.c
	@$(call MKDIR,$(patsubst %/,%,$(dir $@)))
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	$(call RUN,$(TARGET))

clean:
	$(call RMDIR,build)

.PHONY: run clean
