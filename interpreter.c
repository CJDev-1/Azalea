#include <stdio.h>
#include <string.h>

#define HASH_PRIME 145757
#define ASCII_PRIME 186619

struct HashMap {
	const char* keys[64];
	void* values[64];
};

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


int main(void){

	printf("Here is a hashed string: %d", get_index(64, "yelp"));

	return 0;	
}
