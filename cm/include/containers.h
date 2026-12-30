/**
 * @file containers.h
 * @brief C-minus implementasyonundaki veri yapıları.
 *
 * @section containers_stack_sec Stack
 *
 * Normalde stack'ler `random access`e izin vermez, stack'teki bir elemana
 * indeksiyle erişilmez. sadece `top` elemana erişim izni (`pop`/`peek`)
 * verilir, hatta toplam eleman sayısını dönen bir fonksiyon bile
 * verilmeyebilir.
 *
 * Bu stack implementasyonu daha esnek:
 * - Herhangi bir elemana referans alabilirsiniz.
 * - Toplam eleman sayısını alabilirsiniz.
 *
 * Ancak yine de sadece `top` elemanı çekip, `top`tan eleman ekleyip
 * çıkarabilirsiniz.
 *
 * @section containers_map_sec Map
 *
 * @ref map, FNV hash fonksiyonunu ve open addressing yönetmini kullanır.
 * `Key-value` ikilisi şeklinde verileri tutar, farklı uzunlukta `key`lere izin
 * verirken sabit uzunlukta `value` tutabilir.
 */

#ifndef CM_CONTAINERS_H
#define CM_CONTAINERS_H


#include <stddef.h>


/* -- stack -- */

/** @brief stack. */
struct stack {
	/** @cond */
	char *data;
	size_t cap;
	size_t len;
	size_t item_size;
	/** @endcond */
};


/**
 * @brief Yeni bir stack oluşturur.
 *
 * stack için gerekli bellek ayırır. `item_size` parametresi, kullanıcının
 * ekleyeceği elemanların boyutunu belirtir.
 */
void stack_init(struct stack *stack, size_t item_size);

/** @brief stack tarafından ayrılmış balleği temizler. */
void stack_destroy(struct stack *stack);

/** @brief En üstteki elemanı (`top`) stack'ten silip döner. */
void *stack_pop(struct stack *stack);

/** @brief En üstteki n elemanı stack'ten silip döner. */
void *stack_multipop(struct stack *stack, size_t item_count);

/** @brief stack'in en üstüne elemanı ekler ve ona olan bir pointer döner. */
void *stack_push(struct stack *stack, void *item);

/** @brief stack'in en üstüne elemanları ekler, eklenen ilk elemana ait
 * pointer'ı döner. */
void *stack_multipush(struct stack *stack, void *items, size_t item_count);

/** @brief stack'in en üstündeki elemanı döner. */
void *stack_top(struct stack *stack);

/** @brief Baştan `index`inci elemanı döner. */
void *stack_at(struct stack *stack, size_t index);

/** @brief Sondan `index`inci elemanı döner. */
void *stack_peek(struct stack *stack, size_t index);

/** @brief Toplam eleman sayısını döner. */
size_t stack_len(const struct stack *stack);


/* -- map -- */

/** @brief map. */
struct map {
	/** @cond */
	struct map_entry *entries;
	size_t cap;
	size_t used;
	size_t value_size;
	/** @endcond */
};

/** @brief map `entry`lerini tek tek çekebilmek için `iteration handle`. */
struct map_it {
	/** @cond */
	struct map *m;
	size_t i;
	/** @endcond */
};

/** @brief map'te tutulan `key-value` ikilisi, `entry`. */
struct map_entry {
	void *key  /** `Key`, `value`ı işaret eden `unique identifier`. */;
	size_t keylen  /** `Key` içinde tutulan verinin uzunluğu. */;
	char value[]  /** Kullanıcı tarafından `key`e atanmış `value`. */;
};


/**
 * @brief Yeni bir map oluşturur.
 *
 * map için gerekli belleği ayırır. `value_size` parametresi, kullanıcının
 * ekleyeceği `value`ların maksimum boyutunu belirtir.
 */
void map_init(struct map *map, size_t value_size);

/** @brief map tarafından ayrılmış belleği temizler. */
void map_destroy(struct map *map);

/**
 * @brief `Key` ile eşleşen `value`yı döner, `key` bulunamazsa `NULL` döner.
 *
 * `key` parametresi `null-terminated` olmalıdır.
 */
void *map_get(struct map *map, const void *key);

/** @brief `Key` ile eşleşen `value`yı döner, `key` bulunamazsa `NULL` döner. */
void *map_get2(struct map *map, const void *key, size_t keylen);

/**
 * @brief map'e `key-value` ikilisini ekler.
 *
 * @warning map'te daha önce `key` bulunmuyor olmalıdır.
 *
 * `key` parametresi `null-terminated` olmalıdır.
 */
void map_insert(struct map *map, const void *key, const void *value);


/**
 * @brief map'e `key-value` ikilisini ekler.
 *
 * @warning map'te daha önce `key` bulunmuyor olmalıdır.
 */
void map_insert2(struct map *map, const void *key, size_t keylen, const void *value);

/**
 * @brief `Key-value` ikilisini map'ten siler, `value`yu döner.
 *
 * @attention Dönen `value`, bir sonraki map işlemine kadar hayatta kalır.
 *            Kullanıcı, `value`yu kullanmaya devam etmek istiyorsa onu
 *            kopyalamalıdır.
 *
 * `key` parametresi `null-terminated` olmalıdır.
 */
void *map_delete(struct map *map, const void *key);

/**
 * @brief `Key-value` ikilisini map'ten siler, `value`yu döner.
 *
 * @attention Dönen `value`, bir sonraki map işlemine kadar hayatta kalır.
 *            Kullanıcı, `value`yu kullanmaya devam etmek istiyorsa onu
 *            kopyalamalıdır.
 */
void *map_delete2(struct map *map, const void *key, size_t keylen);

/** @brief map'teki `entry`leri tek tek çekecek `iteration handle` hazırlar. */
void map_iter(struct map *map, struct map_it *it);

/**
 * @brief `Iteration handle`dan sıradaki `entry`yi çeker.
 *
 * Tüm `entry`ler çekilmişse, `NULL` döner.
 */
struct map_entry *map_iter_next(struct map_it *it);


#endif
