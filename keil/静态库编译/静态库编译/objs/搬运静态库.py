import shutil
import pathlib

当前路径 = pathlib.Path(__file__).absolute().parent
print(当前路径)
print()
for 路径 in 当前路径.iterdir():
	if (路径.is_dir() and (路径.name!="静态库")):
		for 文件 in 路径.iterdir():
			if (文件.is_file() and (文件.name.endswith(".lib"))):
				print(文件)
				shutil.copy(文件, 当前路径 / "静态库" / 文件.name)
				
print()
print("搬运完成")
input()
