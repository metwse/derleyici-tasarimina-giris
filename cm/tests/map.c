#include "../include/containers.h"

#include <assert.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>


int main(void)
{
	srand(time(NULL));

	struct map m;

	for (int _fuzz = 0; _fuzz < 128; _fuzz++) {
		size_t elem_size = rand() % 32;

		map_init(&m, elem_size);

		char value[elem_size + 1];

		for (size_t i = 0; i <= elem_size; i++)
			value[i] = rand() % 255;

		uint64_t limit = rand() % 4096;
		char values[limit];

		size_t values_total = 0;

		for (uint16_t i = 0; i < limit; i++) {
			value[0] = rand() % 255;

			values[i] = value[0];

			// map does not contain the key
			assert(!map_get2(&m, &i, sizeof(uint16_t)));

			map_insert2(&m, &i, sizeof(uint16_t), value);

			// now it contain
			assert(map_get2(&m, &i, sizeof(uint16_t)));

			assert(!memcmp(map_get2(&m, &i, sizeof(uint16_t)),
					        value, elem_size));

			values_total += value[0];
		}

		if (elem_size) {
			size_t iter_values_total = 0;

			struct map_it it;

			map_iter(&m, &it);

			struct map_entry *e;
			while ((e = map_iter_next(&it)))
				iter_values_total += e->value[0];

			assert(iter_values_total == values_total);
		}

		uint64_t limit2 = limit % (rand() % 2024 + 1);
		// remove all even-numbered keys
		for (uint16_t i = 0; i < limit2; i += 2) {
			value[0] = values[i];

			// check element
			assert(!memcmp(map_get2(&m, &i, sizeof(uint16_t)),
					        value, elem_size));

			// now remove it
			assert(!memcmp(map_delete2(&m, &i, sizeof(uint16_t)),
					           value, elem_size));

			// the key should not present
			assert(!map_get2(&m, &i, sizeof(uint16_t)));
		}

		if (elem_size >= sizeof(uint32_t)) {
			uint64_t limit3 = limit2 % (rand() % 2024 + 1);
			// now insert uint32_t keyed elements
			for (uint32_t i = 0; i < limit3; i += 4)
				map_insert2(&m, &i, sizeof(uint32_t), &i);

			// check uint32_t keyed elements
			for (uint32_t i = 0; i < limit3; i += 4)
				assert(!memcmp(map_get2(&m, &i, sizeof(uint32_t)),
					       &i, sizeof(uint32_t)));
		}

		map_insert(&m, "inserting string", "the string value");
		assert(map_get(&m, "inserting string"));
		assert(!memcmp(map_delete(&m, "inserting string"),
			       "the string value",
			       elem_size));
		assert(!map_delete(&m, "inserting string"));

		map_destroy(&m);
	}

	return EXIT_SUCCESS;
}
