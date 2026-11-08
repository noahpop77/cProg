CC       ?= cc
CFLAGS   ?= -std=c11 -Wall -Wextra -O2

# raylib is built from source into vendor/ and linked statically,
# so the resulting binary has no dependency on libraylib.so.
RAYLIB   := vendor/raylib-6.2
CPPFLAGS := -I$(RAYLIB)/src
LDLIBS   := $(RAYLIB)/src/libraylib.a -lGL -lm -lpthread -ldl -lrt \
            -lX11 -lXrandr -lXi -lXcursor -lXinerama

hello: main.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f hello

.PHONY: clean
