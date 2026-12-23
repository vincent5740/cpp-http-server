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

std::string trim(const std::string& s)
{
	size_t start = s.find_first_not_of(" \t\r\n");
	if (start == std::string::npos) return "";
	size_t end = s.find_last_not_of(" \t\r\n");
	return s.substr(start, end - start + 1);
}

bool parseHeaderLine(const std::string& line, std::string& key, std::string& value) 
{
	size_t pos = line.find(':');
	if (pos == std::string::npos) return false;

	key = trim(line.substr(0, pos));
	value = trim(line.substr(pos + 1));

	if (key.empty()) return false;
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

	std::vector<std::string> headerCases = 
	{
		"Host: example.com",
		"Content-Type: text/html",
		"BadHeaderNoColon",
		": empty-key"
	};

	for (const auto& line : headerCases)
	{
		std::string key, value;
		bool ok = parseHeaderLine(line, key, value);
		if (ok)
		{
			std::cout << "OK: key=" << key << ", value=" << value << "\n";
		}
		else
		{
			std::cout << "BAD: [" << line << "]\n";
		}
	}


	return 0;
}