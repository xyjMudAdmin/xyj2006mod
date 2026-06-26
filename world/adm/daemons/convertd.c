// convertd.c — stub. Lib is UTF-8; no runtime GB<->BIG5 conversion needed.
// Original 7079-line byte-table version saved as convertd.c.broken
// input()/output() pass through unchanged (original only converted for
// BIG5 clients where query_encoding()==1, which this setup never is).

inherit F_DBASE;

string GB2BIG(string str) { return str; }
string BIG2GB(string str) { return str; }

string input(string str, object me)  { return str; }
string output(string str, object me) { return str; }

void done(string arg, object me) { }

void create()
{
    seteuid(getuid());
    set("name", "GB BIG5 converter");
    set("id", "GB BIG5 converter");
}
