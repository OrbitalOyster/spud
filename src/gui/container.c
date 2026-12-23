#include <gui/container.h>
#include <stdlib.h>

struct Container *create_container(int x, int y, unsigned width, unsigned height) {
	struct Container *result = calloc(1, sizeof(struct Container));
	*result = (struct Container) {
		.x = x,
		.y = y,
		.width = width,
		.height = height,
	};
	return result;
}
