#include "../basics.c"




U32
part_one(U8* input, U32 input_length, U64* output)
{
	U32 histogram[1000] = {0};

	U32 pos = 0;
	S32 num = 0; 
	for(; pos < input_length; pos += 2)
	{
		parse_int(input, input_length, &pos, &num);
		++histogram[num];
	}

	U32 top_three[3] = {0};
	
	for(U32 i = 0; i < 1000; ++i)
	{
		if(histogram[i] > histogram[top_three[0]])
		{
			top_three[2] = top_three[1];
			top_three[1] = top_three[0];
			top_three[0] = i;
		}
		else if(histogram[i] > histogram[top_three[1]])
		{
			top_three[2] = top_three[1];
			top_three[1] = i;
		}
		else if(histogram[i] > histogram[top_three[2]])
		{
			top_three[2] = i;
		}
	}
	
	printf("found %d, %d, %d\n", top_three[0], top_three[1], top_three[2]);
	*output = top_three[0] * top_three[1] * top_three[2];

	return 0;
}


U32
part_two(U8* input, U32 input_length, U64* output)
{
	U32 histogram[1000] = {0};

	U32 pos = 0;
	S32 num = 0; 
	for(; pos < input_length; pos += 2)
	{
		parse_int(input, input_length, &pos, &num);
		++histogram[num];
	}

	U32 bottom_three[3] = {0};
	
	for(U32 i = 0; i < 1000; ++i)
	{
		//printf("current: %d %d %d with counts %d %d %d\n", bottom_three[0], bottom_three[1], bottom_three[2], histogram[bottom_three[0]], histogram[bottom_three[1]], histogram[bottom_three[2]]);
		if((histogram[i] < histogram[bottom_three[0]] 
		   && histogram[i] > 0)
		 || histogram[bottom_three[0]] == 0)
		{
			bottom_three[2] = bottom_three[1];
			bottom_three[1] = bottom_three[0];
			bottom_three[0] = i;
		}
		else if((histogram[i] < histogram[bottom_three[1]] 
				&& histogram[i] > 0)
			  || histogram[bottom_three[0]] == 0)
		{
			bottom_three[2] = bottom_three[1];
			bottom_three[1] = i;
		}
		else if((histogram[i] < histogram[bottom_three[2]] 
				&& histogram[i] > 0)
			  || histogram[bottom_three[0]] == 0)
		{
			bottom_three[2] = i;
		}
	}
	
	printf("found %d, %d, %d\n", bottom_three[0], bottom_three[1], bottom_three[2]);
	*output = bottom_three[0] * bottom_three[1] * bottom_three[2];

	return 0;
}



U32
main(U32 argc, U8** argv)
{
	
	InputStruct _input = (InputStruct){0};
	if(read_input(&_input, argv[1]))
	{
		printf("shit\n");
		return 0;
	}
	
	U8* input = _input.input;
	U32 input_size = (U32)_input.filesize;
		

	U64 part_one_output = 0;
	U64 part_two_output = 0;
	part_one(input, input_size, &part_one_output); 
	part_two(input, input_size, &part_two_output); 
	
	printf("Part one: %llu\n", part_one_output);
	printf("Part two: %llu\n", part_two_output);


	return 0;
}

