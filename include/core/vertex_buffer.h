#ifndef VERTEX_BUFFER_H
#define VERTEX_BUFFER_H

#include <context.h>

bool create_vertex_buffer(struct Context *context, struct Vertex *vertices,
                          Uint32 number_of_vertices);

#endif
