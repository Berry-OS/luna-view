CC ?= cc
PKG_CONFIG ?= pkg-config
CFLAGS ?= -O2 -g
CFLAGS += -std=c11 -Wall -Wextra -Iluna-ui
CPPFLAGS += -D_POSIX_C_SOURCE=200809L -D_XOPEN_SOURCE=700
LDLIBS += $(shell $(PKG_CONFIG) --libs glfw3 2>/dev/null) -lm -ldl -lpthread
GLFW_CFLAGS := $(shell $(PKG_CONFIG) --cflags glfw3 2>/dev/null)

TARGET := luna-view
SOURCES := luna-view.c
REQUIRED_HEADERS := luna-ui/luna-ui.h luna-ui/stb_truetype.h luna-ui/stb_image.h luna-ui/stb_image_write.h luna-ui/cssparser.h

.PHONY: all clean check-deps install

all: check-deps $(TARGET)

check-deps:
	@for f in $(REQUIRED_HEADERS); do \
		test -f "$$f" || { echo "Missing required header: $$f" >&2; exit 1; }; \
	done
	@$(PKG_CONFIG) --exists glfw3 || { echo "Missing development package: glfw3" >&2; exit 1; }

$(TARGET): $(SOURCES) $(REQUIRED_HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(GLFW_CFLAGS) -o $@ $(SOURCES) $(LDLIBS)

install: $(TARGET)
	install -Dm755 $(TARGET) "$(DESTDIR)/usr/local/bin/$(TARGET)"
	install -Dm644 luna-view.desktop "$(DESTDIR)/usr/local/share/applications/luna-view.desktop"

clean:
	rm -f $(TARGET)
