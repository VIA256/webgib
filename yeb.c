#define YEB_IMPLEMENTATION
#include "yeb.h"

int main(int argc, char **argv)
{
	bool result = true;
	yeb_init(argv);
	NOB_GO_REBUILD_URSELF_PLUS(argc, argv, "yeb.h");
	
#if defined(_MSC_VER) && !defined(__clang__)
	yeb_incs_append("C:\\Users\\delouser\\Downloads\\raylib-6.2_win64_msvc16\\include");
	yeb_libs_append("C:\\Users\\delouser\\Downloads\\raylib-6.2_win64_msvc16\\lib");
#else
	yeb_incs_append("C:\\Users\\delouser\\Downloads\\raylib-6.2_win64_mingw-w64\\include");
	yeb_libs_append("C:\\Users\\delouser\\Downloads\\raylib-6.2_win64_mingw-w64\\lib");
#endif
	
	yeb_libnames_append("raylib");
#ifdef _WIN32
	yeb_libnames_append("msvcrt");
	yeb_libnames_append("opengl32");
	yeb_libnames_append("gdi32");
	yeb_libnames_append("winmm");
	yeb_libnames_append("kernel32");
	yeb_libnames_append("shell32");
	yeb_libnames_append("user32");
#endif
	
	char *topdir = yeb_alloc_top_path();
	if(!yeb_compile_objects_recurse(topdir)) nob_return_defer(false);
	nob_return_defer(yeb_link_program("webgib"));
	
defer:
	yeb_incs_free();
	NOB_FREE(topdir);
	return (result ? 0 : 1);
}