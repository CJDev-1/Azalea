#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_PRIME 145757
#define ASCII_PRIME 186619



typedef struct hash_map {
	const char** keys;
	void** values;
	int size;
} HashMap;



int ascii_sum(const char* string) {
	int length = strlen(string);
	int result = 0;
	for (int i = 0; i < length; i++) {
		result += string[i];
	}
	return result;
}

int hash(const char* string) {
	int length = strlen(string);
	int hashed_value = length * HASH_PRIME;
	hashed_value += ascii_sum(string) * ASCII_PRIME;
	int result = hashed_value >> 3;

	return result;

}

int get_index(int map_length, const char* key) {
	return hash(key) % map_length;
}

void initialize_map(HashMap* map){
	map->keys = calloc(64, sizeof(char) * 64);
	map->values = calloc(64, sizeof(void*) * 64);
	map->size = 64;
}

void destruct_map(HashMap* map) {
	free(map->keys);
	free(map->values);
}

bool pair_insert(int index, const char* key, void* value, HashMap* map) {
	if (map->keys[index] == 0) {
		map->keys[index] = key;
		map->values[index] = value;
		return true;
	}
	return false;
}

void map_insert(const char* key, void* value, HashMap* map) {
	int index = get_index(64, key);
	if (map->keys[index] != 0 && strcmp(map->keys[index], key) == 0) {
		fprintf(stderr, "Variable was already defined");
		return;
	}

	if (pair_insert(index, key, value, map))
		return;

	for (int i = index; i < map->size; i++) {
		if (pair_insert(i, key, value, map))
			return;
	}
	for (int i = index; i >= 0; i--) {
		if (pair_insert(i, key, value, map))
			return;
	}
}


	void* map_get(const char* key, HashMap* map) {
	int index = get_index(64, key);
	return map->values[index];
}

int main(void){
	HashMap global_map;
	HashMap* global_scope = &global_map;
	initialize_map(global_scope);
	int num = 100;
	int* p_num = &num;
	printf("Inserting key of var1 with value of 5\n");
	map_insert("var1", p_num, global_scope);
	int* gotten_value = map_get("var1", global_scope);

	printf("Getting value of var1 from map: %d", *gotten_value);

	return 0;	
}
