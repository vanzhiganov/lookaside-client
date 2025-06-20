# lookaside client

Dependencies

- `inifile-cpp` - https://github.com/Rookfighter/inifile-cpp
- `openssl` - 
- `curl`

## build 

```shell
make build
```

### Prepare

```shell
mkdir -p ~/.config/lookaside/
```

```shell
cat << EOF >> ~/.config/lookaside/lookaside.ini
[main]
default = first

[first]
endpoint = http://sources.platforma-os.org/upload.cgi
EOF
```


### Run the executable

```shell
./build/lookaside-client [config] <name> [branch] <filename>
./build/lookaside-client <name> <filename>
./build/lookaside-client <name> [branch] <filename>
```
