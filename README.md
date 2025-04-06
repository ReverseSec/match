# match
<img src="https://github.com/user-attachments/assets/5d978ebb-e61a-4d46-b279-e127a59b0161" alt="logo" width="300"/>

match is a lightweight detection engine designed for detection engineers.

## Features
- Supports **Signatures** with wildcards.
- Supports **Strings** with case-insensitivity.
- Supports **Regex** pattern matching.
- Supports **MD5** hash comparison.


## Usage 
`match.exe <config> <binary> ...`

## Example Config (.match)
```yaml
signature -> 13 43 07 67 24 13 09 12 44

signature -> 13 ?? 07 02 ?? 22 11 ??

string -> hello world

regex -> ^[a-zA-Z0-9]+$

md5 -> 5560a714a9eb8fe54dd7a72e528d53b4
```
## License
match is licensed under the MIT License. See the [LICENSE](LICENSE) file for more details.
