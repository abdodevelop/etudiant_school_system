CC = gcc
CFLAGS = -Wall -Wextra -std=c11
PKG_CONFIG ?= pkg-config
GTK_CFLAGS = $(shell $(PKG_CONFIG) --cflags 'gtk4 >= 4.12')
GTK_LIBS = $(shell $(PKG_CONFIG) --libs 'gtk4 >= 4.12')
LDFLAGS = -mwindows
SRCS = main.c gtk_ui.c filiere.c module.c admin.c enseignant.c etudiant.c
TARGET = school_system.exe

.PHONY: all check-gtk clean

all: $(TARGET)

check-gtk:
	@$(PKG_CONFIG) --exists 'gtk4 >= 4.12' || (echo "GTK 4.12+ development files are required." >&2; exit 1)

$(TARGET): $(SRCS) school.h | check-gtk
	$(CC) $(CFLAGS) $(GTK_CFLAGS) -o $(TARGET) $(SRCS) $(LDFLAGS) $(GTK_LIBS)

clean:
	rm -f $(TARGET) database.tmp

