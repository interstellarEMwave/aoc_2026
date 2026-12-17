#include <stdio.h>
#include <stdlib.h>
#include <windows.h>


typedef unsigned __int8 U8;
typedef unsigned __int32 U32;
typedef unsigned __int64 U64;
typedef signed __int8 S8;
typedef signed __int32 S32;
typedef signed __int64 S64;

typedef struct InputStruct
{
	U8* input;
	U64 filesize;
} InputStruct;


#define MAX(a, b) ((a > b) ? a : b)

U32
read_input(InputStruct* input, U8* filepath)
{
	FILE* input_file = fopen(filepath, "rb");
	if(input_file == NULL) 
	{
		printf("Could not find name of file\n");
		return 1;
	}

	fseek(input_file, 0, SEEK_END);
	input->filesize = ftell(input_file);
	if(input->filesize == 0)
	{
		printf("Filesize is 0\n");
		return 2;
	}
	rewind(input_file);

	if(!(input->input = malloc(input->filesize)))
	{
		printf("Failed to allocate %llu bytes for file\n", input->filesize);
		return 3;
	}
	
	U64 read_count = fread(input->input, 1, input->filesize, input_file);
	if(read_count != input->filesize)
	{
		printf("Failed to read entire file.\nOnly read %llu of %llu bytes\n", read_count, input->filesize);
		return 4;
	}

	return 0;
}


U32
parse_int(U8* arr, U32 arr_length, U32* pos, U32* dest)
{
	U32 num = 0;
	U32 i = 0;
	U32 mod = 1;

	if(arr[*pos] == '-')
	{
		mod = -1;
		i = 1;
	}
	while((*pos < arr_length) && ((U8)(arr[*pos] - (U8)'0') < 10))
	{
		num = num*10 + arr[*pos] - (U8)'0';
		++(*pos);
		i = 1;
	}
	
	if(i == 0)
	{
		printf("No digit at position. got character ascii %d\n", arr[*pos]);
		return 1;
	}

	*dest = num * mod;
	
	return 0;
}

U32
U32_to_string(U32 in, U8* dest, U32 dest_length)
{
	U8* rev = (U8*)malloc(dest_length);
	U32 i = 0;
	for(; i < 20 && in > 0; ++i)
	{
		rev[i] = in%10;
		in /= 10;
	}
	for(U32 j = 0; j < i; ++j) dest[i-j-1] = rev[j];

	return 0;
}
