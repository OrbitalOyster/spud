#include <stdio.h>
#include <yaml.h>

void read_yaml() {
  FILE *file = fopen("config.yaml", "rb");
  if (!file) {
    perror("config.yaml");
    return;
  }

  yaml_parser_t parser;
  yaml_event_t event;
  if (!yaml_parser_initialize(&parser)) {
    fclose(file);
    return;
  }
  yaml_parser_set_input_file(&parser, file);

  int depth = 0, done = 0;
  while (!done) {
    if (!yaml_parser_parse(&parser, &event)) {
      fprintf(stderr, "YAML error: %s at line %zu, column %zu\n",
              parser.problem, parser.problem_mark.line + 1,
              parser.problem_mark.column + 1);
      break;
    }
    switch (event.type) {
    case YAML_MAPPING_START_EVENT:
      printf("%*sMAP {\n", depth * 2, "");
      depth++;
      break;
    case YAML_MAPPING_END_EVENT:
      depth--;
      printf("%*s}\n", depth * 2, "");
      break;
    case YAML_SEQUENCE_START_EVENT:
      printf("%*sSEQ [\n", depth * 2, "");
      depth++;
      break;
    case YAML_SEQUENCE_END_EVENT:
      depth--;
      printf("%*s]\n", depth * 2, "");
      break;
    case YAML_SCALAR_EVENT:
      printf("%*s%s\n", depth * 2, "", (char *)event.data.scalar.value);
      break;
    case YAML_STREAM_END_EVENT:
      done = 1;
      break;
    default:
      break;
    }
    yaml_event_delete(&event);
  }
  yaml_parser_delete(&parser);
  fclose(file);
  return;
}
