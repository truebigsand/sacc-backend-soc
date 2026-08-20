# Usage: ./run <category> <number>
$category = $args[0];
$number = [int]$args[1];
$name = "{0}-{1:D3}" -f $category, $number;
$file = "$category/$name";
$libs = @("-lstdc++exp");
if ($number -eq 15) { $libs += "-lws2_32" }  # MJ-015 网络题需要 Winsock

Push-Location $category
g++ "$name.cpp" -std=c++23 @libs -o "$name.exe"
& "./$name.exe"
Pop-Location
