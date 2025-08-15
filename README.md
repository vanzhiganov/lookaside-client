# lookaside client

for ini-file support used the `inifile-cpp` - https://github.com/Rookfighter/inifile-cpp

## build 

```shell
make build
```

## Prepare configuration

```shell
mkdir ~/.config/lookaside/
vi ~/.config/lookaside/config.ini
```

```ini
[main]
default = first

[first]
endpoint = http://fs.acme.com/repo/pkgs/upload.cgi
hash = sha512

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
