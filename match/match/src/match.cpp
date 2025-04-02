#include <iostream>
#include <windows.h>
#include <fstream>
#include <vector>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <regex>
#include <wincrypt.h>

using namespace std;

// shit code ahead!!!

vector<size_t> matchsignature(const vector<uint8_t>& binary, const vector<uint8_t>& signature, const vector<bool>& wildcard)
{
    vector<size_t> matches;

    for (size_t i = 0; i <= binary.size() - signature.size(); i++)
    {
        bool matched = true;

        for (size_t j = 0; j < signature.size(); j++)
        {
            if (!wildcard[j] && binary[i + j] != signature[j])
            {
                matched = false;
                break;
            }
        }
        if (matched)
        {
            matches.push_back(i);
        }
    }

    cout << "[match] signature " << (matches.empty() ? "not matched" : "matched") << " -> ";

    for (size_t i = 0; i < signature.size(); i++)
    {
        if (wildcard[i])
        {
            cout << "?? ";
        }
        else
        {
            cout << hex << setw(2) << setfill('0') << (int)signature[i] << " ";
        }
    }
    cout << endl;

    return matches;
}


vector<size_t> matchstring(const vector<uint8_t>& binary, string str)
{
    vector<size_t> matches;

    transform(str.begin(), str.end(), str.begin(), ::tolower);

    for (size_t i = 0; i <= binary.size() - str.size(); i++)
    {
        string segment(binary.begin() + i, binary.begin() + i + str.size());

        transform(segment.begin(), segment.end(), segment.begin(), ::tolower);

        if (segment == str)
        {
            matches.push_back(i);
        }
    }

    cout << "[match] string " << (matches.empty() ? "not matched" : "matched") << " -> " << str << endl;
    return matches;
}

vector<size_t> matchregex(const vector<uint8_t>& binary, const string& pattern)
{
    vector<size_t> matches;
    string data(binary.begin(), binary.end());
    regex regx(pattern, regex::icase);
    sregex_iterator begin(data.begin(), data.end(), regx), end;
    for (auto iterator = begin; iterator != end; ++iterator)
    {
        matches.push_back(iterator->position());
    }
    cout << "[match] regex " << (matches.empty() ? "not matched" : "matched") << " -> " << pattern << endl;
    return matches;
}

vector<size_t> matchmd5(const vector<uint8_t>& binary, const string& hash) 
{
    HCRYPTPROV Prov;
    HCRYPTHASH Hash;
    BYTE md5hash[16];
    DWORD hashsize = 16;
    vector<size_t> matches;

    CryptAcquireContext(&Prov, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT);
    CryptCreateHash(Prov, CALG_MD5, 0, 0, &Hash);
    CryptHashData(Hash, binary.data(), binary.size(), 0);
    CryptGetHashParam(Hash, HP_HASHVAL, md5hash, &hashsize, 0);

    stringstream md5str;
    md5str << hex << setw(2) << setfill('0');

    for (int i = 0; i < 16; i++)
    {
        md5str << setw(2) << setfill('0') << (int)md5hash[i];
    }

    string realhash = md5str.str();

    if (realhash == hash)
    {
        matches.push_back(0);
    }

    cout << "[match] md5 " << (realhash == hash ? "matched" : "not matched") << " -> " << hash << endl;

    return matches;
}

vector<uint8_t> parsebinary(const string& binaryname)
{
    ifstream binary(binaryname, ios::binary | ios::ate);
    if (!binary.is_open())
    {
        cout << "[match] failed to open binary\n";
        exit(1337);
    }

    size_t binarysize = binary.tellg();
    binary.seekg(0, ios::beg);

    vector<uint8_t> buffer(binarysize);
    if (!binary.read(reinterpret_cast<char*>(buffer.data()), binarysize))
    {
        cout << "[match] failed to read binary\n";
        exit(1337);
    }

    return buffer;
}

void parseconfig(const string& configname, const vector<uint8_t>& binary)
{
    if (configname.size() < 6 || configname.substr(configname.size() - 6) != ".match")
    {
        cout << "[match] invalid config extension";
        exit(1337);
    }

    ifstream configfile(configname);

    if (!configfile.is_open())
    {
        cout << "[match] failed to open config \n";
        exit(1337);
    }

    string content((istreambuf_iterator<char>(configfile)), istreambuf_iterator<char>());
    size_t position = 0;

    while (position < content.size())
    {
        size_t next = content.find('\n', position);
        string config = (next == string::npos) ? content.substr(position) : content.substr(position, next - position);

        position = (next == string::npos) ? content.size() : next + 1;

        if (config.find("signature -> ") == 0)
        {
            vector<uint8_t> signature;
            vector<bool> wildcard;
            istringstream sig(config.substr(13));
            string wildcardstr;
            while (sig >> wildcardstr)
            {
                if (wildcardstr == "??")
                {
                    signature.push_back(0x00);
                    wildcard.push_back(true);
                }
                else
                {
                    signature.push_back(static_cast<uint8_t>(stoi(wildcardstr, nullptr, 16)));
                    wildcard.push_back(false);
                }
            }
            matchsignature(binary, signature, wildcard);
        }
        else if (config.find("string -> ") == 0)
        {
            matchstring(binary, config.substr(10));
        }
        else if (config.find("regex -> ") == 0)
        {
            matchregex(binary, config.substr(9));
        }
        else if (config.find("md5 -> ") == 0)
        {
            matchmd5(binary, config.substr(7));
        }
    }
}

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        cout << "[match] usage -> " << "match.exe <config> <binary>" << endl;
        return 1337;
    }
    string configname = argv[1];
    for (int i = 2; i < argc; i++)
    {
        string binaryname = argv[i];
        cout << "[match] initializing " << binaryname << endl;
        vector<uint8_t> binary = parsebinary(binaryname);

        if (!binary.empty())
        {
            parseconfig(configname, binary);
        }
    }
    return 1337;
}
