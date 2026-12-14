#include "../basics.c"



U32
part_one(U8* input, U32 input_length, U64* result)
{
	U32 btn_nums[5] = {0};
	

	return 0;
}


U32
part_two(U8* input, U32 input_length, U64* result)
{
	return 0;
}




U32
main(U32 argc, U8** argv)
{
	InputStruct _input = (InputStruct){0};
	if(read_input(&_input, argv[1]))
	{
		printf("SHIT\n");
	}
	
	
	U8* input = _input.input;
	U32 input_length = _input.filesize;

	U64 part_one_result = 0;
	U64 part_two_result = 0;
	part_one(input, input_length, &part_one_result);
	part_two(input, input_length, &part_two_result);

	printf("Part one: %llu\n", part_one_result);
	printf("Part two: %llu\n", part_two_result);

	return 0;
}
