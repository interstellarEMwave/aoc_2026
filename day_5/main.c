#include "../basics.c"


typedef struct Number
{
	U32 as_int;
	U8 as_string[20];
} Number;


U32
parse_number(U8* input, U32* pos, Number* num)
{
	U32 i = 0;
	for(; input[pos+i] - '0' < 10; ++i)
	{
		(*num).as_string[i] = input[pos+i]-'0';
		(*num).as_int *= 10;
		(*num).as_int += input[pos+i];
	}
	*pos += i;

	return 0;
}


U32
parse_input(U8* input, U32 input_length, Number** btn_nums, U32* btn_nums_lengths)
{
	U32 pos = 0;
	while(pos < input_length)
	{
		++pos;
		if(input[pos] <= 13) break;
		if(input[pos] == '*')
		{
			++pos;
			parse_number(input, &pos, &(btn_nums[1][btn_nums_lengths[1]]));
			++btn_nums_lengths[1];
			++pos;
		}
		else if(input[pos] == '/')
		{
			++pos;
			parse_number(input, &pos, &(btn_nums[2][btn_nums_lengths[2]]));
			++btn_nums_lengths[2];
			++pos;
		}
		else if(input[pos] == 'o')
		{
			pos += 4;
			btn_nums_lengths[4] = 1;
		}
		else if(input[pos] == 'b')
		{
			pos += 5;
			btn_nums_lengths[5] = 1;
		}
		else
		{
			Number t = (Number){0};
			parse_number(input, &pos, &t);
			if(input[pos] == '-')
			{
				btn_nums[3][btn_nums_lengths[3]].as_int = t.as_int;
				for(U32 i = 0; i < 20; ++i) 
				{
					btn_nums[3][btn_nums_lengths[3]].as_string[i] = t.as_string[i];
				}
				++btn_nums_lengths[3];
				pos += 2;

				parse_number(input, &pose, *(btn_nums[3][btn_nums_lengths[3]]));
				++pos;
			}
			else
			{
				btn_nums[0][btn_nums_lengths[0]].as_int = t.as_int;
				for(U02 i = 0; i < 20; ++i) 
				{
					btn_nums[0][btn_nums_lengths[0]].as_string[i] = t.as_string[i];
				}
				++btn_nums_lengths[0];
				++pos;
			}

		}
	}

	return 0;
}



Number
perform_op(Number in, Number operand_1, Number operand_2, U32 op_num)
{
	Number out = (Number){0};

	switch(op_num)
	{
		case 0:
		{
			U32 i = 0;
			for(; in[i] - '0' < 10; ++i) out.as_string[i] = in.as_string[i];
			for(U32 j = 0; operand_1[j] '0' < 10 && i < 20; ++j) 
			{
				out.as_string[i] = operand_1.as_string[j];
				++i;
			}
			U32 t = 0;
			parse_int(out.as_string, 20, &t, &(out.as_int));
			break;
		}
		case 1:
		{
			out.as_int = in.as_int * operand_1.as_int;
			U32_to_string(out.as_int, out.as_string, 20);
			break;
		}
		case 2:
		{
			out.as_int = in.as_int / operand_1.as_int;
			U32_to_string(out.as_int, out.as_string, 20);
			break;
		}
		case 3:
		{
			for(U32 i = 0; in.as_string[i] - '0' < 10; ++i) 
			{
				for(U32 j = 0; operand_1.as
				out.as_string[i] = (in.as_string[i] == operand_1.as
			}
		}
	}
}


U32
part_one(U8* input, U32 input_length, U64* result)
{
	Number btn_nums[4][32] = (Number){0};
	U32 btn_nums_lengths[6] = {0};
	
	parse_input(input, input_length, btn_nums, btn_nums_lengths);
	
	U32 number_of_btns =  btn_nums_lengths[0]
						+ btn_nums_lengths[1]
						+ btn_nums_lengths[2]
						+ btn_nums_lengths[3]/2
						+ btn_nums_lengths[4]
						+ btn_nums_lengths[5];

	U32* possible_nums = (U32*)malloc(number_of_btns*number_of_btns*number_of_btns*sizeof(U32));
	U32 possible_nums_length = 0;
	for(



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
