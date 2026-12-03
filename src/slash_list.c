#include <slash/slash.h>
#include <stdint.h>
#include <string.h>

#include <sys/queue.h>

static SLIST_HEAD(slash_list_head_s, slash_command) slash_list_head = {0};

struct slash_command * slash_list_iterate(slash_list_iterator * iterator) {

	/* First element */
	if (iterator->element == NULL) {
		iterator->element = SLIST_FIRST(&slash_list_head);
		return iterator->element;
	}

	iterator->element = SLIST_NEXT(iterator->element, next);
	return iterator->element;
}

struct slash_command * slash_list_find_name(const char * name) {

	struct slash_command * found = NULL;
	struct slash_command * cmd;
	slash_list_iterator i = {0};
	while ((cmd = slash_list_iterate(&i)) != NULL) {

		if (strcmp(cmd->name, name) == 0) {
			found = cmd;
			break;
		}

		continue;
	}

	return found;
}

int slash_list_add(struct slash_command * item) {

	struct slash_command * cmd;
	if ((cmd = slash_list_find_name(item->name)) != NULL) {
		SLIST_REMOVE(&slash_list_head, cmd, slash_command, next);
		SLIST_INSERT_HEAD(&slash_list_head, item, next);
		return 1;
	} else {
		SLIST_INSERT_HEAD(&slash_list_head, item, next);
		return 0;
	}
}

int slash_list_remove(const struct slash_command * item) {

	struct slash_command * cmd;
	if ((cmd = slash_list_find_name(item->name)) != NULL) {  // Check that the command exists in the global list
		SLIST_REMOVE(&slash_list_head, cmd, slash_command, next);
		return 0;
	} else {
		return -1;
	}
}

int slash_list_init(void) {

	/**
	 * GNU Linker symbols. These will be autogenerate by GCC when using
	 * __attribute__((section("slash"))
	 */
	__attribute__((weak)) extern struct slash_command __start_slash;
	__attribute__((weak)) extern struct slash_command __stop_slash;

	slash_list_iterator iterator = {0};
	iterator.element = &__start_slash;

	while (iterator.element != &__stop_slash) {
		slash_list_add(iterator.element);

		iterator.element++;
	}

	return 0;
}
