#include "../basics.c"



U32
part_one(U8* input, U32 input_length, U64* result)
{
	U64 num = 0;

	U32 pos = 0;
	while(pos < input_length)
	{
		U32 colours[7][20] = {0};
		U32 colours_lengths[7] = {0};
		
		U32 row_pos = 0;
		for(; input[pos] > 13; ++pos)
		{
			U32 t = 0;
			switch(input[pos])
			{
				case '?': t = 0; break;
				case 'r': t = 1; break;
				case 'o': t = 2; break;
				case 'y': t = 3; break;
				case 'g': t = 4; break;
				case 'b': t = 5; break;
				case 'v': t = 6; break;
				default:
				{
					printf("FUCK parsing error %d\n", input[pos]);
					return 1;
				}
			}
			
			if(colours_lengths[t] > 10)
			{
				printf("FUCCCCCC\n");
				return 3;
			}

			colours[t][colours_lengths[t]] = row_pos;
			++colours_lengths[t];
			++row_pos;
		}
		pos += 2;
		
		
		U32 number_of_unique_specified = 0;
		for(U32 i = 1; i < 7; ++i)
		{
			if(colours_lengths[i] > 0) ++ number_of_unique_specified;
		}
		
		if(number_of_unique_specified < 2) 
		{
			num += 1;
			continue;
		}

		
		if(row_pos > 20)
		{
			printf("row longer than expected: %d > 20\n", row_pos);
			return 2;
		}
		for(U32 num_instr = 2; num_instr < row_pos; ++num_instr)
		{
			U32 mod_positions[20] = {0};
			U8 cont = 0;

			for(U32 i = 1; i < 7; ++i)
			{
				for(U32 j = 0; j < colours_lengths[i]; ++j)
				{
					U32 t = mod_positions[colours[i][j]%num_instr];

					if(t != 0 && t != i) 
					{
						cont = 1;
						break;
					}
					else 
					{
						mod_positions[colours[i][j]%num_instr] = i;
					}
				}
				
				if(cont == 1) break;
			}


			if(!cont)
			{
				num += num_instr;
				break;
			}
		}
		
	}
	
	*result = num;
	return 0;
}


U32
part_two(U8* input, U32 input_length, U64* result)
{
	U32 pos = 0;
	U32 row_pos = 0;

	U32* colours[7] = {0};
	U32 colours_lengths[7] = {0};
	U32 colours_max_lengths[7] = {0};

	for(U32 i = 0; i < 7; ++i)
	{
		colours[i] = (U32*)malloc(1024*sizeof(U32));
		if(colours[i] == NULL)
		{
			printf("ERR: failed to allocate enough space in malloc %d*(%d)\n", (U32)sizeof(U32), 1024);
			return 1;
		}
		colours_max_lengths[i] = 1024;
	}
	
	while(pos < input_length)
	{
		for(; input[pos] > 13; ++pos)
		{
			U32 t = 0;
			switch(input[pos])
			{
				case '?': t = 0; break;
				case 'r': t = 1; break;
				case 'o': t = 2; break;
				case 'y': t = 3; break;
				case 'g': t = 4; break;
				case 'b': t = 5; break;
				case 'v': t = 6; break;
				default:
				{
					printf("FUCK parsing error %d\n", input[pos]);
					return 2;
				}
			}

			if(colours_lengths[t] == colours_max_lengths[t])
			{
				U32* temp_ptr = (U32*)realloc(colours[t], colours_max_lengths[t]*2*sizeof(U32));
				if(temp_ptr == NULL)
				{
					printf("ERR: failed to allocate enough space in realloc %d*(%d -> %d)\n", (U32)sizeof(U32), colours_max_lengths[t], colours_max_lengths[t]*2);
					return 3;
				}
				colours[t] = temp_ptr;
				colours_max_lengths[t] *= 2;
			}

			colours[t][colours_lengths[t]] = row_pos;
			++colours_lengths[t];
			++row_pos;
		}
		pos += 2;
	}

	
	U32 number_of_unique_specified = 0;
	for(U32 i = 1; i < 7; ++i)
	{
		if(colours_lengths[i] > 0) ++ number_of_unique_specified;
	}
	
	if(number_of_unique_specified < 2) 
	{
		*result = 1;
		return 0;
	}
	



	U32* mod_positions = (U32*)malloc(row_pos*sizeof(U32));	
	if(mod_positions == NULL)
	{
			printf("ERR: failed to allocate enough space in malloc %d*(%d)\n", (U32)sizeof(U32), row_pos);
			return 1;
	}
	
	U32 max_colours_length = 0;
	for(U32 i = 1; i < 7; ++i)
	{
		if(colours_lengths[i] > max_colours_length)
		{
			max_colours_length = colours_lengths[i];
		}
	}
	
	for(U32 num_instr = 2; num_instr < row_pos; ++num_instr)
	{
		memset(mod_positions, 0, num_instr * sizeof(U32));
		U8 cont = 0;

		for(U32 j = 0; j < max_colours_length; ++j)
		{
			for(U32 i = 1; i < 7; ++i)
			{
				if(j >= colours_lengths[i]) continue;

				U32 t = mod_positions[colours[i][j]%num_instr];

				if(t != 0 && t != i) 
				{
					cont = 1;
					break;
				}
				else 
				{
					mod_positions[colours[i][j]%num_instr] = i;
				}
			}

			if(cont) break;
		}

		if(!cont)
		{
			*result = num_instr;
			break;
		}
	}

	return 0;
}


U32
main(U32 argc, U8** argv)
{
	InputStruct _input = (InputStruct){0};
	if(read_input(&_input, argv[1]))
	{
		printf("SHIT\n");
		return 1;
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
