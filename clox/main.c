#include <stdio.h>
#include <stdlib.h>

#define ERR_AND_EXIT                                                           \
  do {                                                                         \
    exit_code = 1;                                                             \
    goto exit;                                                                 \
  } while (0)

typedef struct _linked_list_node {
  const char *value;
  struct _linked_list_node *previous, *next;
} node_t;

typedef struct _linked_list {
  node_t *head, *tail;
} linked_list_t;

void ll_dealloc(linked_list_t *restrict ll);
void ll_display(linked_list_t *restrict ll, int node_count);
int ll_push(linked_list_t *restrict ll, const char *value);

/**
 * Challenge for the first chapter: create a double-linked list data structure
 * and API. A helper builder (Makefile) must be created also. */
int main(int argc, const char *argv[]) {
  static linked_list_t ll;
  static int exit_code = 0;

  if (argc < 2) {
    fprintf(stderr, "No args provided for dynamic linked list!\n");
    fprintf(stderr, "Usage: <binpath> [args...]\n");
    ERR_AND_EXIT;
  }

  for (int i = 1; i < argc; i++) {
    if (!ll_push(&ll, argv[i])) {
      fprintf(stderr, "Failed to push %d° item from argv: %s\n", i + 1,
              argv[i]);
      ERR_AND_EXIT;
    }
  }

  ll_display(&ll, argc - 1);

exit:
  ll_dealloc(&ll);
  return exit_code;
}

void ll_dealloc(linked_list_t *restrict ll) {
  static node_t *n, *temp;

  if (!ll)
    return;

  n = ll->head;

  while (n) {
    temp = n->next;
    free(n);
    n = temp;
  }

  ll->head = NULL;
  ll->tail = NULL;
}

void ll_display(linked_list_t *restrict ll, int node_count) {
  printf("%d nodes were allocated:\n", node_count);

  for (node_t *n = ll->head; n; n = n->next) {
    if (n == ll->head)
      printf("[<HEAD>");

    printf(" -> '%s'", n->value);

    if (n == ll->tail)
      printf(" <TAIL>]\n");
  }
}

int ll_push(linked_list_t *restrict ll, const char *value) {
  static node_t *ptr;

  if (!ll)
    return 0;

  else if (!(ptr = malloc(sizeof(node_t))))
    return 0;

  ptr->value = value;
  ptr->next = NULL;

  if (ll->tail) {
    ptr->previous = ll->tail;
    ll->tail->next = ptr;
  } else
    // No tail means also no head.
    ll->head = ptr;

  ll->tail = ptr;
  return 1;
}
