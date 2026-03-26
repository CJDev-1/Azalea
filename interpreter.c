#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_PRIME 145757
#define ASCII_PRIME 186619



typedef struct hash_map {
	const char** keys;
	void** values;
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

void initalize_map(HashMap map){
	map.keys = calloc(64, sizeof(char) * 64);
	map.values = calloc(64, sizeof(void*) * 64);
}

void map_insert(const char* key, void* value, HashMap map) {
	int index = get_index(64, key);
	map.values[index] = value;
}

int main(void){

	int* test_array;
	size_t test_array_size = sizeof(int) * 32;

	test_array = calloc(32, test_array_size);

	test_array[0] = 35;

	printf("Here is first element: %d", test_array[29]);

	free(test_array);

	return 0;	
}
