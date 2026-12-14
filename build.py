import os
import sys
import pathlib
import subprocess

SRC_DIRS = ["src", "src/core", "src/scene_menu", "src/scene_game"]
EXE = "Balls Crusher.exe"
SRC = []
OBJ = []

if not os.path.exists("build") or not os.path.isdir("build"):
	os.mkdir("build")
if not os.path.exists("build/obj") or not os.path.isdir("build/obj"):
	os.mkdir("build/obj")

for src_dir in SRC_DIRS:
	for file in os.listdir(src_dir):
		src_path = pathlib.Path(src_dir).joinpath(file)
		if src_path.suffix != ".cpp":
			continue

		SRC.append(str(src_path))
		OBJ.append(str(pathlib.Path("build/obj").joinpath(file).with_suffix(".o")))

def asset():
	if os.path.getmtime("tool/res2code.cpp") < os.path.getmtime("tool/res2code.exe"):
		return

	cwd = os.getcwd()
	os.chdir("tool")
	subprocess.call(["g++", "res2code.cpp", "-o", "res2code.exe"])
	os.chdir(cwd)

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
		LFLAGS.append("-mwindows")

	print(f"-- Configuration: {CONFIG}")

	print("-- RC")
	subprocess.call(["windres", "asset/resource.rc", "build/obj/resource.o"])
	OBJ.append("build/obj/resource.o")

	print("-- Res2code")
	asset()
	subprocess.call(["tool/res2code.exe"])

	print("-- Compiling")
	for i in range(len(SRC)):
		print(f" {SRC[i]}")
		subprocess.call([
			"g++",
			*CFLAGS,
			"-c", SRC[i],
			"-o", OBJ[i],
		])

	print("-- Linking")
	subprocess.call([
		"g++",
		*OBJ,
		"-o", "build/" + EXE,
		*LFLAGS,
	])

def run():
	os.chdir("build")
	subprocess.call([EXE])

def build_run():
	build()
	run()

def clean():
	for file in os.listdir("build"):
		path = pathlib.Path("build").joinpath(file)
		if path.suffix in [".o", ".exe", ".pdb"]:
			os.remove(str(path))

	for file in os.listdir("build/obj"):
		os.remove(str(pathlib.Path("build/obj").joinpath(file)))

ACTIONS = {
	"build": build,
	"run": run,
	"buildrun": build_run,
	"clean": clean,
	"asset": asset,
}

ACTION = "build"
if len(sys.argv) > 1:
	if len(sys.argv) == 2 and sys.argv[1][0] == '-':
		ACTION = "build"
	else:
		ACTION = sys.argv[1].lower()

ACTIONS[ACTION]()
