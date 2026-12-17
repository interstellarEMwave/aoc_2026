#include "../basics.c"

U32 map_positive[12] = {4, 0, 3, 0, 0, 0, 1, 0, 6, 0, 5, 2}; 

S32
map(U8 c)
{
	return map_positive[(c-'b')>>1];
}


U32
part_one(U8* input, U32 input_length, U64* result)
{
	S32 field_pos = 0;
	U64 num = 0;	
	for(U32 pos = 0; pos < input_length; ++pos)
	{
		if(input[pos] < 'b') break;

		S32 field_next = map(input[pos]);
		num += (U64)((field_next - field_pos + 5)%6 + 1);
		field_pos = field_next%6;
	}

	*result = num;
	return 0;
}




U32
part_two(U8* input, U32 input_length, U64* result)
{
	U32 histogram[7] = {0};
	
	for(U32 pos = 0; pos < input_length; ++pos)
	{
		if(input[pos] < 'b') break;
		++histogram[map(input[pos])];
	}

	
	U64 num = 1;
	U32 jump = 5;
	for(U32 i = 6; i > 0; --i)
	{
		if(histogram[i] > 0)
		{
			num += jump + 6*(histogram[i]-1);
			jump = 5;
		}
		else --jump;
	}

	*result = num;
	return 0;
}



U32
main(U32 argc, U8** argv)
{
	InputStruct _input = (InputStruct){0};
	if(read_input(&_input, argv[1]))
	{
		printf("SHIT\n");
		return 0;
	}

	U8* input = _input.input;
	U32 input_length = _input.filesize;

	U64 part_one_result = 0;
	U64 part_two_result = 0;
	
	part_one(input, input_length, &part_one_result);
	part_two(input, input_length, &part_two_result);
	
	printf("part one: %llu\n", part_one_result);
	printf("part two: %llu\n", part_two_result);

	return 0;
}
