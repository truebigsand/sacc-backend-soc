#!/usr/bin/env bash
#-pthread 供 MJ-014/015 的 std::thread 使用，对其它题目无副作用。
set -euo pipefail

category="${1:?用法：./run.sh <category> <number>}"
number="${2:?用法：./run.sh <category> <number>}"
name=$(printf "%s-%03d" "$category" "$number")

g++ "$category/$name.cpp" -std=c++23 -pthread -o "$category/$name"
"./$category/$name"
