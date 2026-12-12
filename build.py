import os
import sys
import pathlib
import subprocess

BIN_DIR = "build"
OBJ_DIR = "build/obj"
SRC_DIRS = ["src", "src/core", "src/scene_game"]
EXE = str(pathlib.Path(BIN_DIR).joinpath("game.exe"))
SRC = []
OBJ = []

if not os.path.exists(BIN_DIR) or not os.path.isdir(BIN_DIR):
	os.mkdir(BIN_DIR)
if not os.path.exists(OBJ_DIR) or not os.path.isdir(OBJ_DIR):
	os.mkdir(OBJ_DIR)

for src_dir in SRC_DIRS:
	for file in os.listdir(src_dir):
		src_path = pathlib.Path(src_dir).joinpath(file)
		if src_path.suffix != ".cpp":
			continue

		SRC.append(str(src_path))
		OBJ.append(str(pathlib.Path(OBJ_DIR).joinpath(file).with_suffix(".o")))

def build():
	CONFIG = "debug"
	if len(sys.argv) == 2 and sys.argv[1][0] == '-':
		CONFIG = sys.argv[1][1:].lower()
	elif len(sys.argv) > 2 and sys.argv[2][0] == '-':
		CONFIG = sys.argv[2][1:].lower()

	CFLAGS = ["-std=c++20", "-Iraylib/include", "-Wall"]
	LFLAGS = ["-Lraylib/lib", "-lraylib", "-lwinmm", "-lgdi32"]

	if CONFIG not in ["debug", "release"]:
		print(f"Warning: Unknown configuration '{CONFIG}', Fallback to 'debug'")
		CONFIG = "debug"

	if CONFIG == "debug":
		CFLAGS.append("-O0")
		CFLAGS.append("-g")
	elif CONFIG == "release":
		CFLAGS.append("-O3")

	print(f"-- Configuration: {CONFIG}")

	new_obj = False
	for i in range(len(SRC)):
		new_obj = True
		print(f" {SRC[i]}")
		subprocess.call([
			"g++",
			*CFLAGS,
			"-c", SRC[i],
			"-o", OBJ[i],
		])

	if new_obj:
		print("-- Linking")
		subprocess.call([
			"g++",
			*OBJ,
			"-o", EXE,
			*LFLAGS,
		])
	else:
		print("-- Executable is already up to date")

def run():
	subprocess.call([EXE])

def build_run():
	build()
	run()

def clean():
	for file in os.listdir(BIN_DIR):
		path = pathlib.Path(BIN_DIR).joinpath(file)
		if path.suffix in [".o", ".exe", ".pdb"]:
			os.remove(str(path))

	for file in os.listdir(OBJ_DIR):
		os.remove(str(pathlib.Path(OBJ_DIR).joinpath(file)))

ACTIONS = {
	"build": build,
	"run": run,
	"buildrun": build_run,
	"clean": clean,
}

ACTION = "build"
if len(sys.argv) > 1:
	ACTION = sys.argv[1].lower()

ACTIONS[ACTION]()
