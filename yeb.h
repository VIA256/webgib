#ifndef YEB_H_
#define YEB_H_

#ifndef YEBDEF
#define YEBDEF
#endif
#define NOBDEF YEBDEF




#include "nob.h"







#if defined(_WIN32)
#	define PATH_SLASH '\\'
#	define PATH_SLASH_CSTR "\\"
#else
#	define PATH_SLASH '/'
#	define PATH_SLASH_CSTR "/"
#endif





YEBDEF void yeb_init(char **argv);

YEBDEF char *yeb_alloc_exec_path();
YEBDEF char *yeb_alloc_top_path();
YEBDEF char *yeb_alloc_wrk_path();
YEBDEF char *yeb_alloc_out_path();

NOBDEF void nob_sb_trailing_slash(Nob_String_Builder *sb);

YEBDEF bool yeb_compile_object(const char *srcfile);
YEBDEF bool yeb_compile_objects_recurse(const char *parent);
YEBDEF bool yeb_link_program(const char *name);



#ifndef yeb_cc_include
#  if defined(_MSC_VER) && !defined(__clang__)
#    define yeb_cc_include(cmd, path) nob_cmd_append(cmd, nob_temp_sprintf("/I%s", (path)))
#  else
#    define yeb_cc_include(cmd, path) nob_cmd_append(cmd, nob_temp_sprintf("-I%s", (path)))
#  endif
#endif // yeb_cc_include

#ifndef yeb_cc_library
#  if defined(_MSC_VER) && !defined(__clang__)
#    define yeb_cc_library(cmd, path) nob_cmd_append(cmd, nob_temp_sprintf("/LIBPATH:%s", (path)))
#  else
#    define yeb_cc_library(cmd, path) nob_cmd_append(cmd, nob_temp_sprintf("-L%s", (path)))
#  endif
#endif // yeb_cc_library

#ifndef yeb_cc_library_name
#  if defined(_MSC_VER) && !defined(__clang__)
#    define yeb_cc_library_name(cmd, name) nob_cmd_append(cmd, nob_temp_sprintf("%s.lib", (name)))
#  else
#    define yeb_cc_library_name(cmd, name) nob_cmd_append(cmd, nob_temp_sprintf("-l%s", (name)))
#  endif
#endif // yeb_cc_library_name

#ifndef yeb_cc_compile_only
# if defined(_MSC_VER) && !defined(__clang__)
#   define yeb_cc_compile_only(cmd) nob_cmd_append(cmd, "/c")
# else
#   define yeb_cc_compile_only(cmd) nob_cmd_append(cmd, "-c")
# endif
#endif // yeb_cc_compile_only




YEBDEF void yeb_incs_append(const char *incpath);
YEBDEF void yeb_incs_free();

YEBDEF void yeb_libs_append(const char *libpath);
YEBDEF void yeb_libs_free();

YEBDEF void yeb_libnames_append(const char *libname);
YEBDEF void yeb_libnames_free();

#endif //YEB_H_





#ifdef YEB_IMPLEMENTATION

#define NOB_IMPLEMENTATION
#include "nob.h"



static Nob_File_Paths YEB_INCLUDES = {0};

YEBDEF void yeb_incs_append(const char *incpath)
{
	nob_da_append(&YEB_INCLUDES, incpath);
}

YEBDEF void yeb_incs_free()
{
	nob_da_free(YEB_INCLUDES);
}



static Nob_File_Paths YEB_LIBRARIES = {0};

YEBDEF void yeb_libs_append(const char *libpath)
{
	nob_da_append(&YEB_LIBRARIES, libpath);
}

YEBDEF void yeb_libs_free()
{
	nob_da_free(YEB_LIBRARIES);
}



typedef Nob_File_Paths Yeb_Names;
static Yeb_Names YEB_LIBRARY_NAMES = {0};

YEBDEF void yeb_libnames_append(const char *libname)
{
	nob_da_append(&YEB_LIBRARY_NAMES, libname);
}

YEBDEF void yeb_libnames_free()
{
	nob_da_free(YEB_LIBRARY_NAMES);
}



static char **YEB_ARGV = NULL;
YEBDEF void yeb_init(char **argv)
{
	YEB_ARGV = argv;
}


//TODO change theses to yeb_temp_???_path()
//i think it would warrant adding a secondary yeb_alt temp arena and associated functions
//might be worth doing in general
YEBDEF char *yeb_alloc_exec_path()
{
	NOB_ASSERT(YEB_ARGV);
	
	Nob_String_Builder execdir_sb = {0};
	nob_sb_append_cstr(&execdir_sb, nob_temp_dir_name(YEB_ARGV[0]));
	if(execdir_sb.count == 0) nob_sb_append_cstr(&execdir_sb, ".");
	nob_sb_trailing_slash(&execdir_sb);
	nob_sb_append_null(&execdir_sb);
	return execdir_sb.items;
}

YEBDEF char *yeb_alloc_top_path()
{
	NOB_ASSERT(YEB_ARGV);
	
	Nob_String_Builder topdir_sb = {0};
	char *execpath = yeb_alloc_exec_path();
	nob_sb_append_cstr(&topdir_sb, execpath);
	NOB_FREE(execpath);
	nob_sb_append_cstr(&topdir_sb, "top");
	nob_sb_trailing_slash(&topdir_sb);
	nob_sb_append_null(&topdir_sb);
	return topdir_sb.items;
}

YEBDEF char *yeb_alloc_wrk_path()
{
	NOB_ASSERT(YEB_ARGV);
	
	Nob_String_Builder wrkdir_sb = {0};
	char *execpath = yeb_alloc_exec_path();
	nob_sb_append_cstr(&wrkdir_sb, execpath);
	NOB_FREE(execpath);
	nob_sb_append_cstr(&wrkdir_sb, "wrk");
	nob_sb_trailing_slash(&wrkdir_sb);
	nob_sb_append_null(&wrkdir_sb);
	return wrkdir_sb.items;
}

YEBDEF char *yeb_alloc_out_path()
{
	NOB_ASSERT(YEB_ARGV);
	
	Nob_String_Builder outdir_sb = {0};
	char *execpath = yeb_alloc_exec_path();
	nob_sb_append_cstr(&outdir_sb, execpath);
	NOB_FREE(execpath);
	nob_sb_append_cstr(&outdir_sb, "out");
	nob_sb_trailing_slash(&outdir_sb);
	nob_sb_append_null(&outdir_sb);
	return outdir_sb.items;
}





NOBDEF void nob_sb_trailing_slash(Nob_String_Builder *sb)
{
	if(sb->count == 0
	|| sb->items[sb->count - 1] != PATH_SLASH)
		nob_sb_append_cstr(sb, PATH_SLASH_CSTR);
}

// EXPECTS srcfile looks like: "anyhome/top/anydir/anything.c"
// creates file				   "anyhome/wrk/anydir_anything.o(bj)"
YEBDEF bool yeb_compile_object(const char *srcfile)
{
	bool result = true;
	
	size_t mark = nob_temp_save();
	size_t outfile_len = strlen(srcfile);
#if defined(_MSC_VER) && !defined(__clang__)
	outfile_len += 2;
	char *outfile = nob_temp_strndup(srcfile, outfile_len);
	outfile[outfile_len - 3] = 'o';
	outfile[outfile_len - 2] = 'b';
	outfile[outfile_len - 1] = 'j';
#else
	char *outfile = nob_temp_strdup(srcfile);
	outfile[outfile_len - 1] = 'o';
#endif
	char *outname = outfile;
	size_t outname_len = outfile_len;

	for(int i = 0; i < outname_len; i++)
	{
		if(5 >= outname_len) nob_return_defer(false);
		char tmp = outname[5];
		outname[5] = '\0';
		if(strcmp(PATH_SLASH_CSTR"top"PATH_SLASH_CSTR, outname) == 0)
		{
			strcpy(outname, PATH_SLASH_CSTR"wrk"PATH_SLASH_CSTR);
			outname[5] = tmp;
			outname += 5;
			outname_len -= 5;
			break;
		}
		outname[5] = tmp;
		outname++;
		outname_len--;
		i--;
	}
	for(int i = 0; i < outname_len; i++)
	{
		if(outname[i] == PATH_SLASH) outname[i] = '_';
	}
	
	Nob_Cmd cmd = {0};
	nob_cc(&cmd);
	nob_cc_flags(&cmd);
	
	char *execdir = yeb_alloc_exec_path();
	yeb_cc_include(&cmd, execdir);
	
	nob_da_foreach(const char *, inc, &YEB_INCLUDES)
	{
		yeb_cc_include(&cmd, *inc);
	}
	
	yeb_cc_compile_only(&cmd);
	nob_cc_output(&cmd, outfile);
	nob_cc_inputs(&cmd, srcfile);
	nob_return_defer(nob_cmd_run(&cmd));
	
defer:
	nob_cmd_free(cmd);
	nob_temp_rewind(mark);
	NOB_FREE(execdir);
	return result;
}

YEBDEF bool yeb_compile_objects_recurse(const char *parent)
{
	bool result = true;
	Nob_File_Paths children = {0};
	Nob_String_Builder child_sb = {0};
	
	size_t temp_mark = nob_temp_save();
	if(!nob_read_entire_dir(parent, &children)) nob_return_defer(false);
	for(size_t i = 0; i < children.count; i++)
	{
		if(strcmp(children.items[i], ".") == 0) continue;
		if(strcmp(children.items[i], "..") == 0) continue;
		
		nob_sb_append_cstr(&child_sb, parent);
		nob_sb_trailing_slash(&child_sb);
		nob_sb_append_cstr(&child_sb, children.items[i]);
		nob_sb_append_null(&child_sb);
		
		Nob_File_Type type = nob_get_file_type(child_sb.items);
		if(type < 0) nob_return_defer(false);
		switch(type)
		{
		case NOB_FILE_DIRECTORY:
			nob_return_defer(yeb_compile_objects_recurse(child_sb.items));
			break;
		case NOB_FILE_REGULAR:
			if(child_sb.count >= 3 && strcmp(".c", child_sb.items + child_sb.count - 3) == 0)
			{
				nob_return_defer(yeb_compile_object(child_sb.items));
			}
			break;
		case NOB_FILE_SYMLINK:
		case NOB_FILE_OTHER:
			break;
		default: NOB_UNREACHABLE("Nob_File_Type");
		}
		
		nob_da_free(child_sb);
		memset(&child_sb, 0, sizeof(Nob_String_Builder));
	}
defer:
	nob_temp_rewind(temp_mark);
	nob_da_free(children);
	if(child_sb.items) nob_sb_free(child_sb);
	return result;
}

YEBDEF bool yeb_link_program(const char *name)
{
	bool result = true;
	
	char *wrkdir = yeb_alloc_wrk_path();
	size_t wrkdir_len = strlen(wrkdir);
	
	Nob_Cmd cmd = {0};
	nob_cc(&cmd);
	nob_cc_flags(&cmd);
	
	Nob_String_Builder out_sb = {0};
	char *outdir = yeb_alloc_exec_path();
	nob_sb_append_cstr(&out_sb, outdir);
	NOB_FREE(outdir);
	nob_sb_append_cstr(&out_sb, name);
	nob_sb_append_null(&out_sb);
	nob_cc_output(&cmd, out_sb.items);
	
	Nob_File_Paths children = {0};
	size_t mark = nob_temp_save();
	if(!nob_read_entire_dir(wrkdir, &children)) nob_return_defer(false);
	for(size_t i = 0; i < children.count; i++)
	{
		size_t child_len = strlen(children.items[i]);
		
		if(strcmp(children.items[i], ".") == 0) continue;
		if(strcmp(children.items[i], "..") == 0) continue;
		
#if defined(_MSC_VER) && !defined(__clang__)
		if(child_len > 4 && strcmp(children.items[i] + child_len - 4, ".obj") != 0) continue;
#else
		if(child_len > 2 && strcmp(children.items[i] + child_len - 2, ".o") != 0) continue;
#endif
		
		char *inputfile = nob_temp_alloc(wrkdir_len + child_len + 1);
		strcpy(inputfile, wrkdir);
		strcpy(inputfile + wrkdir_len, children.items[i]);
		inputfile[wrkdir_len + child_len] = '\0';
		
		nob_cc_inputs(&cmd, inputfile);
	}
	
#if defined(_MSC_VER) && !defined(__clang__)
	nob_cmd_append(&cmd, "/link");
#endif
	
	nob_da_foreach(const char *, name, &YEB_LIBRARY_NAMES)
	{
		yeb_cc_library_name(&cmd, *name);
	}
	
	nob_da_foreach(const char *, lib, &YEB_LIBRARIES)
	{
		yeb_cc_library(&cmd, *lib);
	}
	
	nob_return_defer(nob_cmd_run(&cmd));
	
defer:
	nob_cmd_free(cmd);
	nob_temp_rewind(mark);
	nob_sb_free(out_sb);
	nob_da_free(children);
	NOB_FREE(wrkdir);
	return result;
}

#endif /*YEB_IMPLEMENTATION*/