#!/usr/bin/env python
import os
import sys
from methods import print_error

libname = "FmodGodot"
so_number = 1

def verify_godot_cpp():
    if not (os.path.isdir("godot-cpp") and os.listdir("godot-cpp")):
        print_error("""godot-cpp is not available within this folder, as Git submodules haven't been initialized.
    Run the following command to download godot-cpp:

        git submodule update --init --recursive""")
        sys.exit(1)

localEnv = Environment(tools=["default"], PLATFORM="")
# Uses same default value as godot-cpp for target
if ARGUMENTS.get("target", "template_debug") in ["editor", "template_debug"]:
    localEnv["build_profile"] = "build_profile_editor.json"
else:
    localEnv["build_profile"] = "build_profile.json"

customs = ["custom.py"]
customs = [os.path.abspath(path) for path in customs]

opts = Variables(customs, ARGUMENTS)
opts.Update(localEnv)

Help(opts.GenerateHelpText(localEnv))

verify_godot_cpp();

env = SConscript("godot-cpp/SConstruct", {"api_version":4.8, "env": localEnv.Clone()})
# To make includes less verbose

def logging_suffix() -> str:
    if env["target"] in ["editor", "template_debug"]:
        return "L"
    return ""

def cpp_version(version: str):
    if env.get("is_msvc", False):
        env.Append(CXXFLAGS=["/std:%s" % version])
    else:
        env.Append(CXXFLAGS=["-std=%s" % version])

def linux_config():
    suffix = env['target']
    lib_filename = "{}{}.{}{}".format("lib", libname, suffix, env.subst('$SHLIBSUFFIX'))
    if env["platform"] == "linux":
        env.Append(LIBS=["libfmod%s" % logging_suffix(), "libfmodstudio%s" % logging_suffix()])
        env.Append(LINKFLAGS=["-Wl,-soname,{}.{}".format(lib_filename, so_number)])
def windows_config():
    if env["platform"] == "windows":
        env.Append(LIBS=["fmod%s_vc" % logging_suffix(), "fmodstudio%s_vc" % logging_suffix()])
def macos_config():
    if env["platform"] == "macos":
        env.Append(LIBS=['libfmod%s.dylib' % logging_suffix(), 'libfmodstudio%s.dylib' % logging_suffix()])
        env.Append(
            LINKFLAGS=[
                "-framework",
                "Cocoa",
                "-Wl,-undefined,dynamic_lookup",
                "-rpath", "@loader_path/.."
            ]
        )
def ios_config():
    if env["platform"] == "ios":
        env.Append(LIBS=['libfmod%s_iphoneos.a' % logging_suffix(), 'libfmodstudio%s_iphoneos.a' % logging_suffix()])
        env.Append(LINKFLAGS=[
            '-Wl,-undefined,dynamic_lookup', "-miphoneos-version-min=" + env["ios_min_version"]
        ])
def android_config():
    suffix = env['target']
    lib_filename = "{}{}.{}{}".format("lib", libname, suffix, env.subst('$SHLIBSUFFIX'))
    if env["platform"] == "android":
        env.Append(LIBS=['libfmod%s.so' % logging_suffix(), 'libfmodstudio%s.so' % logging_suffix()])
        env.Append(LINKFLAGS=["-Wl,-soname,{}.{}".format(lib_filename, so_number)])
def gen_docs():
    if env["target"] in ["editor", "template_debug"]:
        try:
            doc_data = env.GodotCPPDocData("src/gen/doc_data.gen.cpp", source=Glob("doc_classes/*.xml"))
            sources.append(doc_data)
        except AttributeError:
            print("Not including class reference as we're targeting a pre-4.3 baseline.")
def godot_cpp_includes():
    source_path = [
        os.path.join("godot-cpp", "include", "godot_cpp"),
        os.path.join("godot-cpp", "gen", "include", "godot_cpp"),
    ]
    env.Append(CPPPATH=[env.Dir(d) for d in source_path])
godot_cpp_includes()
# For reference:
# - CCFLAGS are compilation flags shared between C and C++
# - CFLAGS are for C-specific compilation flags
# - CXXFLAGS are for C++-specific compilation flags
# - CPPFLAGS are for pre-processor flags
# - CPPDEFINES are for pre-processor defines
# - LINKFLAGS are for linking flags

# tweak this if you want to use different folders, or more folders, to store your source code in.
env.Append(
    CPPPATH=[
        "src/",
        "src/scene/",
        "src/audio_streams/",
        "src/scene/2d/",
        "src/scene/3d",
        "src/binding/studio",
        "src/binding/",
        "headers/",
    ])
sources = [
    Glob("src/*.cpp"),
    Glob("src/scene/*.cpp"),
    Glob("src/audio_streams/*.cpp"),
    Glob("src/scene/2d/*.cpp"),
    Glob("src/scene/3d/*.cpp"),
    Glob("src/binding/*.cpp"),
    Glob("src/binding/studio/*.cpp"),
]
if env["target"] == "editor":
    env.Append(
    CPPPATH=[
        "src/editor/",
        "src/editor/plugins/",
        "src/editor/nodes/",
    ])
    sources.append([
        Glob("src/editor/*.cpp"),
        Glob("src/editor/plugins/*.cpp"),
        Glob("src/editor/nodes/*.cpp"),
    ])



cpp_version("c++20");
linux_config();
windows_config();
# Currently poorly supported by plugin Untested.
macos_config()
ios_config();
android_config();

gen_docs();

env.Append(LIBPATH=["libs/%s/%s" % (env["platform"], env["arch"])])
suffix = env['target']
lib_filename = "lib{}.{}{}".format(libname, suffix, env.subst('$SHLIBSUFFIX'))
library = env.SharedLibrary(
    "plugin_template/bin/{}/{}/{}".format(env["platform"], env["arch"], lib_filename),
    source=sources,
)
Default(library)
