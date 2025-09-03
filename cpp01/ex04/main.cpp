#include <cstdlib>
#include <string>
#include <iostream>
#include <fstream>

int main(int argc , char ** argv)
{
    if(argc != 4)
        return 0;
    std :: ifstream in_file(argv[1], std::ifstream::in);

    std :: ofstream new_file;

    std::string new_file_name(argv[1]);
	new_file_name.append(".replace");

    std::string s1(argv[2]);
	std::string s2(argv[3]);
    std::string file_content;


    if(!in_file.is_open())
        return 0;

    std::getline(in_file, file_content, '\0'); // get infile content until \0 (EOF)
    new_file.open(new_file_name.c_str());
    int idx; 
	// while s1 is still on the file
	while ((idx = file_content.find(s1)) != -1)
	{
		file_content.erase(idx, s1.length());
		file_content.insert(idx, s2);
	}
	new_file << file_content;

	in_file.close();
	new_file.close();

    return 0;
}

