# lookaside client

Dependencies

- `inifile-cpp` - https://github.com/Rookfighter/inifile-cpp
- `openssl` - 
- `libcurl-devel`

## build 

```shell
make build
```

## Prepare configuration

```shell
mkdir ~/.config/lookaside/
vi ~/.config/lookaside/lookaside.ini
```

```ini
[main]
default = first

[first]
endpoint = http://fs.acme.com/repo/pkgs/upload.cgi
hash = sha512
authtype = password
user = ...
password = ...

[second]
endpoint = http://sources.domain.com/repo/pkgs/upload.cgi
```

### Run the executable

```shell
./build/lookaside-client [config] <name> [branch] <filename>
./build/lookaside-client <name> <filename>
./build/lookaside-client <name> [branch] <filename>
```

If the `config` not specified then will be used value specified in va `main.default` in config.ini.
