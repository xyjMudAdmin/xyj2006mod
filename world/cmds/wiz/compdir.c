// compdir.c — recursively compile every .c under a directory, log failures.
// Usage:  compdir /d/city
inherit F_CLEAN_UP;

int ccount, cfailed;

void do_dir(string dir)
{
    string *files;
    int i;

    files = get_dir(dir + "/");
    if (!arrayp(files)) return;
    for (i = 0; i < sizeof(files); i++) {
        string fn;
        string path;
        string ob;
        string err;
        fn = files[i];
        if (fn == "." || fn == "..") continue;
        path = dir + "/" + fn;
        if (file_size(path) == -2) {
            do_dir(path);
        } else if (sizeof(fn) > 2 && fn[<2..] == ".c") {
            ob = path[0..<3];
            err = catch(call_other(ob, "??"));
            ccount++;
            if (err) {
                cfailed++;
                log_file("compdir", path + " : " + err + "\n");
            }
        }
    }
}

int main(object me, string dir)
{
    if (!dir || dir == "") { write("用法: compdir /d/city\n"); return 1; }
    ccount = 0; cfailed = 0;
    rm("/log/compdir");
    write("Compiling everything under " + dir + " ...\n");
    do_dir(dir);
    write(sprintf("Done. Compiled %d files, %d failed.\n", ccount, cfailed));
    write("Failures logged to /log/compdir\n");
    return 1;
}
