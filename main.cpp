#include<iostream>
#include<string>
#include<sstream>
#include<vector>

bool parseRequestLine(const std::string& line, std::string& method, std::string& path, std::string& version)
{
	if (line.empty()) return false;

	std::istringstream iss(line);
	if (!(iss >> method >> path >> version)) return false;

	std::string extra;
	if (iss >> extra) return false;

	if (version.rfind("HTTP/", 0) != 0) return false;

	return true;
}

int main()
{
	std::vector<std::string> cases = {
		"GET /index.html HTTP/1.1",
		"",
		"GET /only-two"
	};

	for (const auto& line : cases) 
	{
		std::string method, path, version;
		bool ok = parseRequestLine(line, method, path, version);
		if (ok)
		{
			std::cout << "OK: method=" << method
				<< ", path=" << path
				<< ", version=" << version << "\n";
		}
		else
		{
			std::cout << "BAD: [" << line << "]\n";
		}
	}

	return 0;
}