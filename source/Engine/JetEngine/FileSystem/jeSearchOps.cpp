#ifndef _WIN32
#include "PESearchOps.h"
#include <stdio.h>
#include <dirent.h>
#include <fnmatch.h>
#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>

namespace PE {

    struct _find_search_t
    {
        char* pattern;
        char* curfn;
        char* directory;
        int dirlen;
        DIR *dirfd;
    };

    intptr_t _findfirst(const char* pattern, struct _finddata_t *data)
    {
        _find_search_t *fs = new _find_search_t;
        fs->curfn = NULL;
        fs->pattern = NULL;

        const char* mask = strrchr(pattern, '/');
        if (mask)
        {
            fs->dirlen = static_cast<int>(mask - pattern);
            mask++;
            fs->directory = (char*)malloc(fs->dirlen+1);
            memcpy(fs->directory, pattern, fs->dirlen);
            fs->directory[fs->dirlen] = 0;
        }
        else
        {
            mask = pattern;
            fs->directory = strdup(".");
            fs->dirlen = 1;
        }

        fs->dirfd = opendir(fs->directory);
        if (!fs->dirfd)
        {
            _findclose((intptr_t)fs);
            return -1;
        }

        if (strcmp(mask, "*.*") == 0)
            mask += 2;
        
        fs->pattern = strdup(mask);

        if (_findnext((intptr_t)fs, data) < 0)
        {
            _findclose((intptr_t)fs);
            return -1;
        }

        return (intptr_t)fs;
    }

    int _findnext(intptr_t id, struct _finddata_t *data)
    {
        _find_search_t *fs = reinterpret_cast<_find_search_t*>(id);

        dirent *entry = NULL;
        for (;;)
        {
            if (!(entry = readdir(fs->dirfd)))
                return -1;
            
            if (fnmatch(fs->pattern, entry->d_name, 0) == 0)
                break;
        }

        if (fs->curfn)
            free(fs->curfn);

        data->name = fs->curfn = strdup(entry->d_name);

        size_t namelen = strlen(entry->d_name);
        char* xfn = new char[fs->dirlen+1+namelen+1];
        sprintf(xfn, "%s%s", fs->directory, entry->d_name);

        struct stat stat_buf;
        if (stat(xfn, &stat_buf))
        {
            data->attrib = _A_NORMAL;
            data->size = 0;
        }
        else
        {
            if (S_ISDIR(stat_buf.st_mode))
                data->attrib = _A_SUBDIR;
            else
                data->attrib = _A_NORMAL;

            data->size = (unsigned long)stat_buf.st_size;
        }

        PE_SAFE_DELETE_ARRAY(xfn);

        if (data->name[0] == '.')
            data->attrib = _A_HIDDEN;

        return 0;
    }

    int _findclose(intptr_t id)
    {
        int ret = 0;
        _find_search_t *fs = reinterpret_cast<_find_search_t*>(id);

        ret = fs->dirfd ? closedir(fs->dirfd) : 0;
        free(fs->pattern);
        free(fs->directory);
        if (fs->curfn)
            free(fs->curfn);
        PE_SAFE_DELETE(fs);

        return ret;
    }
}

#endif
