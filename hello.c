// SPDX-License-Identifier: BSD-3-Clause
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/list.h>

MODULE_AUTHOR("Andreev Olexandr <ol.andreev24@gmail.com>");
MODULE_DESCRIPTION("Hello file for Lab4");
MODULE_LICENSE("Dual BSD/GPL");

// Структура для елемента списку
struct hello_time {
	ktime_t time;
	struct list_head list;
};

// Статична змінна голови списку
static LIST_HEAD(hello_list);

// Параметр модуля
static unsigned int print_count = 1;
module_param(print_count, uint, 0644);
MODULE_PARM_DESC(print_count, "Number of times to print Hello, world! (default: 1)");

static int __init hello_init(void)
{
	int i;
	struct hello_time *entry;

	// Перевірка параметрів
	if (print_count == 0 || (print_count >= 5 && print_count <= 10))
		printk(KERN_WARNING "hello: Warning: print_count is %u\n", print_count);

	if (print_count > 10) {
		printk(KERN_ERR "hello: Error: print_count %u is too large\n", print_count);
		return -EINVAL;
	}

	// Вивід повідомлень та збереження часу
	for (i = 0; i < print_count; i++) {
		printk(KERN_EMERG "Hello, world! (%d/%d)\n", i + 1, print_count);

		// Виділення пам'яті для нового елемента
		entry = kmalloc(sizeof(*entry), GFP_KERNEL);
		if (!entry) {
			printk(KERN_ERR "hello: Failed to allocate memory\n");
			continue;
		}

		// Збереження поточного часу
		entry->time = ktime_get();

		// Додавання до списку
		INIT_LIST_HEAD(&entry->list);
		list_add_tail(&entry->list, &hello_list);
	}

	printk(KERN_INFO "hello: Module loaded successfully\n");
	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_time *entry, *tmp;
	int count = 0;

	printk(KERN_INFO "hello: Printing event times:\n");

	// Прохід по списку з вилученням елементів
	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		printk(KERN_INFO "hello: Event %d: %lld ns\n",
		       ++count, ktime_to_ns(entry->time));

		// Вилучення з списку та звільнення пам'яті
		list_del(&entry->list);
		kfree(entry);
	}

	printk(KERN_INFO "hello: Total events processed: %d\n", count);
	printk(KERN_INFO "Goodbye, world!\n");
}

module_init(hello_init);
module_exit(hello_exit);

