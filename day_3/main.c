#include "../basics.c"


typedef struct Coordinate
{
	S32 x;
	S32 y;
} Coordinate;


U32
find_tree_coordinates(U8* input, U32 input_length, Coordinate** _coords, U32* _coords_length, U32* _height, U32* _width)
{
	U32 width = 0;
	for(U32 i = 0; i < input_length; ++i)
	{
		if(input[i] < '#')
		{
			width = i;
			break;
		}
	}

	U32 height = input_length/(width + 2) + (input_length%(width+2) == 0);
	*_width = width;
	*_height = height;
	
	
	Coordinate* coords = malloc(width * height * sizeof(Coordinate));
	if(coords == NULL)
	{
		printf("Failed to allocate space for Coordinate array of size %d\n", width*height * (U32)sizeof(Coordinate));
		return 1;
	}

	U32 coords_length = 0;
	for(U32 pos = 0; pos < input_length; ++pos)
	{
		if(input[pos] == '#')
		{
			coords[coords_length].x = pos%(width + 2);
			coords[coords_length].y = pos/(width + 2);
			++coords_length;
		}
	}
	
	*_coords_length = coords_length;
	*_coords = realloc(coords, coords_length * sizeof(Coordinate));
	return 0;
}



U32
part_one(U8* input, U32 input_length, U64* result)
{
	Coordinate* coords;
	U32 coords_length;
	U32 width;
	U32 height;

	if(find_tree_coordinates(input, input_length, &coords, &coords_length, &width, &height))
	{
		return 1;
	}
	
	U64 num = 0;
	for(U32 i = 0; i < coords_length; ++i)
	{
		for(U32 j = i+1; j < coords_length; ++j)
		{
			if(coords[j].x - coords[i].x == coords[j].y - coords[i].y)
			{
				U32 corners[4] = {0};
				corners[0] = i;
				corners[3] = j;
				U32 has_top_right = 0;
				for(U32 k = i+1; coords[k].y == coords[i].y && coords[k].x <= coords[j].x; ++k)
				{
					if(coords[k].x == coords[j].x)
					{
						has_top_right = 1;
						corners[1] = k; 	
						break;
					}
				}
				if(!has_top_right) continue;

				U32 has_bottom_left = 0;
				for(U32 k = j-1; coords[k].y == coords[j].y && coords[k].x >= coords[i].x; --k)
				{
					if(coords[k].x == coords[i].x)
					{
						has_bottom_left = 1;
						corners[2] = k; 	
						break;
					}
				}
				if(has_bottom_left) ++num;
			}
		}
	}

	*result = num;
	return 0;
}


U32
part_two(U8* input, U32 input_length, U64* result)
{
	Coordinate* coords;
	U32 coords_length;
	U32 width;
	U32 height;

	if(find_tree_coordinates(input, input_length, &coords, &coords_length, &width, &height))
	{
		return 1;
	}
	
	U64 num = 0;
	for(U32 i = 0; i < coords_length; ++i)
	{
		for(U32 j = i+1; j < coords_length; ++j)
		{
			S32 diff_x = coords[j].x - coords[i].x;
			S32 diff_y = coords[j].y - coords[i].y;
			
			if((coords[j].y == coords[i].y)    //Cannot be corner 3 (2)
			|| (diff_x <= - diff_y)            //Cannor be corner 3 (4)
			|| ((abs(diff_x) + diff_y)%2 != 0))//Grid aligned rotation doesnt exist
			{
				continue; 
			}
				
			S32 sidelength = diff_y;
			Coordinate corner_2 = (Coordinate){
				coords[i].x + (sidelength + diff_x)/2,
				coords[i].y + (sidelength - diff_x)/2
				};
			Coordinate corner_4 = (Coordinate){
				coords[j].x - (sidelength + diff_x)/2,
				coords[j].y - (sidelength - diff_x)/2
				};
			
			//Impossible coordinate
			if((corner_2.x < 0 || corner_2.y < 0)
			|| (corner_4.x < 0 || corner_4.y < 0)) 
			{
				continue;
			}


			U8 corner_2_exists = 0;
			U8 corner_4_exists = 0;

			for(U32 k = i+1; k < j; ++k)
			{
				if((coords[k].x == corner_2.x)
				&& (coords[k].y == corner_2.y))
				{
					corner_2_exists = 1;
				}

				if((coords[k].x == corner_4.x)
				&& (coords[k].y == corner_4.y))
				{
					corner_4_exists = 1;
				}
			}

			if(corner_2_exists && corner_4_exists) ++num;
		}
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

	printf("Part one: %llu\n", part_one_result);
	printf("Part two: %llu\n", part_two_result);
}
