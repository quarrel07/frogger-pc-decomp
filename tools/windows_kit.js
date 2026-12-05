// windows_kit.js (kit.js in the kit): the checks and joins of the Windows kit. tools/windows_kit.py makes the kit and explains it.
// Windows Script Host runs it (cscript, part of Windows). It reads and writes only the kit's own folder. Only "clock" changes anything
// outside: the PC's clock, which it sets back. Commands: check [any-dll], join a, join b, report, clock
var fs = new ActiveXObject("Scripting.FileSystemObject");
var HERE = fs.GetParentFolderName(WScript.ScriptFullName) + "\\", WORK = HERE + "work\\", BYTE = {}, WAY = 0, ENDING = null, CHANGED = false;

function quit(status) { ENDING = status; WScript.Quit(status); }
function stop(text) {
  if (CHANGED) throw new Error(text);       // the clock has to be set back first
  WScript.Echo("STOPPED: " + text); quit(2);
}
function done(name, text) {         // RUN.BAT looks for these files: a script that breaks off can still end with status 0
  var f = fs.CreateTextFile(WORK + name, false);
  f.WriteLine(text);
  f.Close();
}
function open(path) {
  var s = new ActiveXObject("ADODB.Stream");
  s.Type = 1; s.Open(); s.LoadFromFile(path);
  return s;
}
function read(path) {               // every byte is one character: bytes.bin says which
  var s, t = "", size = fs.GetFile(path).Size;
  if (WAY == 1) {
    s = fs.OpenTextFile(path, 1, false, 0);
    if (size) t = s.Read(size);
  } else {
    s = new ActiveXObject("ADODB.Stream");
    s.Type = 2; s.Charset = "windows-1252"; s.Open(); s.LoadFromFile(path);
    t = s.ReadText(-1);
  }
  s.Close();
  if (t.length != size) stop(path + ": " + t.length + " characters for " + size + " bytes");
  return t;
}
function lines(path) {
  var f = fs.OpenTextFile(path, 1), out = [], x;
  while (!f.AtEndOfStream) { x = f.ReadLine(); if (x !== "") out.push(x.split("|")); }
  f.Close();
  return out;
}
function learn() {                  // bytes.bin holds the bytes 0 to 255: each one has to be read as a different character
  var t, i, c, size = fs.GetFile(HERE + "bytes.bin").Size, f;
  for (WAY = 1; WAY <= 2; WAY++) {
    BYTE = {};
    if (WAY == 1) {                 // some languages of Windows read two bytes as one character, or stop
      try { f = fs.OpenTextFile(HERE + "bytes.bin", 1, false, 0); t = f.Read(size); f.Close(); } catch (e) { t = ""; }
      if (t.length != size) continue;
    } else t = read(HERE + "bytes.bin");
    for (i = 0; i < t.length; i++) {
      c = t.charCodeAt(i);
      if (BYTE[c] !== undefined) break;
      BYTE[c] = i;
    }
    if (i == 256 && t.length == 256) return;
  }
  stop("this PC can not read bytes.bin: two different bytes are the same character, or it is not the right file");
}
function number(t, at) { return BYTE[t.charCodeAt(at)] + 256 * BYTE[t.charCodeAt(at + 1)] + 65536 * BYTE[t.charCodeAt(at + 2)] + 16777216 * BYTE[t.charCodeAt(at + 3)]; }

function sha1(t) {
  var n = t.length, h0 = 0x67452301, h1 = 0xEFCDAB89 | 0, h2 = 0x98BADCFE | 0, h3 = 0x10325476, h4 = 0xC3D2E1F0 | 0;
  var total = ((n + 8) >> 6) + 1, w = new Array(80), k, i, j, p, v, f, a, b, c, d, e, x;
  for (k = 0; k < total; k++) {
    for (i = 0; i < 16; i++) {
      v = 0;
      for (j = 0; j < 4; j++) { p = k * 64 + i * 4 + j; v = (v << 8) | (p < n ? BYTE[t.charCodeAt(p)] : p == n ? 128 : 0); }
      w[i] = v;
    }
    if (k == total - 1) { w[14] = 0; w[15] = n * 8; }
    for (i = 16; i < 80; i++) { x = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16]; w[i] = (x << 1) | (x >>> 31); }
    a = h0; b = h1; c = h2; d = h3; e = h4;
    for (i = 0; i < 80; i++) {
      if (i < 20) f = ((b & c) | (~b & d)) + 0x5A827999;
      else if (i < 40) f = (b ^ c ^ d) + 0x6ED9EBA1;
      else if (i < 60) f = ((b & c) | (b & d) | (c & d)) + 0x8F1BBCDC;
      else f = (b ^ c ^ d) + 0xCA62C1D6;
      x = (((a << 5) | (a >>> 27)) + f + e + w[i]) | 0;
      e = d; d = c; c = (b << 30) | (b >>> 2); b = a; a = x;
    }
    h0 = (h0 + a) | 0; h1 = (h1 + b) | 0; h2 = (h2 + c) | 0; h3 = (h3 + d) | 0; h4 = (h4 + e) | 0;
  }
  function hex(q) { var s = "", m; for (m = 28; m >= 0; m -= 4) s += "0123456789abcdef".charAt((q >>> m) & 15); return s; }
  return hex(h0) + hex(h1) + hex(h2) + hex(h3) + hex(h4);
}

// The differences between two files: in named time stamps, in named unused bytes, and all others. Only "other" or a size makes them different.
function compare(a, b, ranges) {
  var r = { stamp: 0, unused: 0, other: 0, first: -1, size: a.length - b.length }, n = Math.min(a.length, b.length), i, j, k, kind;
  for (i = 0; i < n; i += 2048) {
    if (a.substr(i, 2048) == b.substr(i, 2048)) continue;
    for (j = i; j < Math.min(n, i + 2048); j++) {
      if (a.charCodeAt(j) == b.charCodeAt(j)) continue;
      kind = "other";
      for (k = 0; k < ranges.length; k++) if (j >= ranges[k][0] && j < ranges[k][0] + ranges[k][1]) { kind = ranges[k][2]; break; }
      r[kind]++;
      if (kind == "other" && r.first < 0) r.first = j;
    }
  }
  r.ok = !r.other && !r.size;
  return r;
}
function ranges(name) {
  var out = [], rows, i;
  if (name == "none") return out;
  rows = lines(HERE + "ranges\\" + name);
  for (i = 0; i < rows.length; i++) {
    if (rows[i][2] != "stamp" && rows[i][2] != "unused") stop("ranges\\" + name + " can not be read");
    out.push([parseInt(rows[i][0], 10), parseInt(rows[i][1], 10), rows[i][2]]);
  }
  return out;
}
function against(made, known, name) {       // made and known: paths inside the kit
  if (!fs.FileExists(HERE + known)) stop("the kit's " + known + " is missing");
  if (!fs.FileExists(HERE + made)) return null;
  return compare(read(HERE + made), read(HERE + known), ranges(name));
}
function words(r) {
  if (!r) return "MISSING: it was not made";
  var apart = [];
  if (r.stamp) apart.push(r.stamp + " time stamp bytes");
  if (r.unused) apart.push(r.unused + " bytes that nothing uses");
  if (r.ok) return apart.length ? "the same, apart from " + apart.join(" and ") : "the same, every byte";
  return "DIFFERENT: " + r.other + " other bytes" + (r.first < 0 ? "" : ", the first at 0x" + r.first.toString(16)) + (r.size ? ", size " + (r.size > 0 ? "+" : "") + r.size : "") +
    (apart.length ? "; also " + apart.join(" and ") : "");
}

function check(any) {
  var rows = lines(HERE + "tools.txt"), bad = [], dll = "", i, path, got;
  if (HERE.indexOf(" ") >= 0) stop("the kit's folder has a space in its path: Visual C++ 4.2 can not use that");
  if (fs.FolderExists(HERE + "work")) stop("there is a work folder already. Move it away first: nothing is deleted or replaced here");
  for (i = 0; i < rows.length; i++) {
    path = HERE + "tools\\" + rows[i][1];
    got = fs.FileExists(path) ? sha1(read(path)) : "not there";
    if (rows[i][2] == "dll") dll = got == rows[i][0] ? "4.10.6038, the one that was tested" : got == "not there" ? "none here, so Windows takes its own" : "ANOTHER ONE, SHA-1 " + got;
    if (got != rows[i][0] && !(rows[i][2] == "dll" && any)) bad.push("  tools\\" + rows[i][1] + ": " + (got == "not there" ? got : "SHA-1 " + got + ", it must be " + rows[i][0]));
  }
  if (bad.length) stop("these files are missing or not the right ones (README.txt says where they come from):\n" + bad.join("\n"));
  WScript.Echo("Your tools are the right ones. MSVCRT40.DLL beside them: " + dll);
  fs.CreateFolder(HERE + "work");
  var from = open(HERE + "bytes.bin"), to = new ActiveXObject("ADODB.Stream"), t = read(HERE + "bytes.bin");
  to.Type = 1; to.Open();                   // the way that join writes, tried before anything is compiled
  from.Position = 100; to.Write(from.Read(156));
  from.Position = 0; to.Write(from.Read(100));
  to.SaveToFile(WORK + "written.bin", 1);
  from.Close(); to.Close();
  if (read(WORK + "written.bin") != t.substr(100) + t.substr(0, 100)) stop("this PC does not write files as expected");
  done("dll.txt", dll);
}

// join: the object that the known result was made from has to be the same as this PC's, apart from its time stamp. Then the contents
// of its sections (and its time stamp) are copied from this PC's object. Everything else is the kit's: see README.txt.
function join(which) {
  var rows = lines(HERE + "join_" + which + ".txt"), failed = 0, i, j, r, ops, from, kit, out;
  for (i = 0; i < rows.length; i++) {       // this PC's object | its known bytes | the recipe | the new object
    r = against(rows[i][0], rows[i][1], "object");
    if (!r || !r.ok) {
      WScript.Echo("NOT JOINED: " + rows[i][0] + " is " + (r ? "different from the known one" : "missing"));
      failed++;
      continue;
    }
    if (fs.FileExists(HERE + rows[i][3])) fs.MoveFile(HERE + rows[i][3], HERE + rows[i][3] + ".before");
    ops = lines(HERE + rows[i][2] + ".txt");
    from = open(HERE + rows[i][0]); kit = open(HERE + rows[i][2] + ".bin");
    out = new ActiveXObject("ADODB.Stream");
    out.Type = 1; out.Open();
    for (j = 0; j < ops.length; j++) {      // C | place | size: from this PC's object. K | size: the next bytes of the kit's
      if (ops[j][0] == "C") { from.Position = parseInt(ops[j][1], 10); out.Write(from.Read(parseInt(ops[j][2], 10))); }
      else if (ops[j][0] == "K") out.Write(kit.Read(parseInt(ops[j][1], 10)));
      else stop(rows[i][2] + ".txt can not be read");
    }
    if (kit.Position != kit.Size) stop(rows[i][2] + ".bin was not used up");
    out.SaveToFile(HERE + rows[i][3], 1);
    from.Close(); kit.Close(); out.Close();
  }
  WScript.Echo("join " + which + ": " + (rows.length - failed) + " of " + rows.length + " objects joined");
  if (!failed) done("joined_" + which + ".txt", rows.length + " objects");
  quit(failed ? 1 : 0);
}

function report(clock) {
  var info = {}, rows = lines(HERE + "info.txt"), text = [], groups = [], count = {}, all = true, i, g, r, exe = {}, known, mixed;
  function say(x) { text.push(x); WScript.Echo(x); }
  for (i = 0; i < rows.length; i++) info[rows[i][0]] = rows[i][1];
  say(clock ? "THE RESULTS WITH THE CLOCK SET. The clock only stands in for the original's time stamps." : "THE RESULTS");
  say("MSVCRT40.DLL beside the tools: " + (fs.FileExists(WORK + "dll.txt") ? lines(WORK + "dll.txt")[0][0] : "unknown"));
  say("Commands that failed: " + (fs.FileExists(WORK + "failed.txt") ? lines(WORK + "failed.txt").join("; ") : "none"));
  if (fs.FileExists(WORK + "failed.txt")) all = false;
  rows = lines(HERE + (clock ? "compare_clock.txt" : "compare.txt"));
  if (String(rows.length) != info[clock ? "rows_clock" : "rows"]) stop("the kit's list of files to compare is not complete: " + rows.length + " rows");
  for (i = 0; i < rows.length; i++) {       // group | made | known | ranges
    g = rows[i][0];
    if (!count[g]) { groups.push(g); count[g] = { same: 0, all: 0, stamp: 0, unused: 0 }; }
    r = against(rows[i][1], rows[i][2], rows[i][3]);
    count[g].all++;
    if (r) { count[g].stamp += r.stamp; count[g].unused += r.unused; }
    if (r && r.ok) count[g].same++;
    else { all = false; if (g != "A" && g != "B") say("  " + rows[i][1] + ": " + words(r)); }
    if (g == "A" || g == "B") exe[g] = { r: r, made: HERE + rows[i][1], known: rows[i][2], ranges: rows[i][3] };
  }
  for (i = 0; i < groups.length; i++) {
    g = groups[i];
    if (g != "A" && g != "B") say(g + ": " + count[g].same + " of " + count[g].all + " the same as the known ones. Left out, and counted: " +
      count[g].stamp + " time stamp bytes" + (count[g].unused ? " and " + count[g].unused + " bytes that nothing uses" : ""));
  }
  say("");
  say("Without the stand-ins (A), " + info.source + ". It is NOT the original. Compared with the known one: " + words(exe.A.r) + ".");
  say("With the stand-ins (B), the same objects with " + info.note + ". Compared with the original, " + (exe.B.r && exe.B.r.ok ? "ONLY WITH THESE STAND-INS: " : "") + words(exe.B.r) + ".");
  for (g in exe) {
    if (!exe[g].r) continue;
    say(g + "'s SHA-1 here: " + sha1(read(exe[g].made)) + " (the known one: " + info["sha1_" + g] + ")");
    known = exe[g == "A" ? "B" : "A"];
    mixed = compare(read(exe[g].made), read(HERE + known.known), ranges(known.ranges));
    if (mixed.ok) { all = false; say("A AND B ARE MIXED UP: this " + g + " is the other one."); }
  }
  say(all ? "EVERYTHING IS AS EXPECTED. That includes the stand-ins in B: it is not a result of the recovered source alone." : "NOT EVERYTHING IS AS EXPECTED: see above.");
  i = fs.CreateTextFile(WORK + (clock ? "REPORT_CLOCK.TXT" : "REPORT.TXT"), true);
  i.WriteLine(text.join("\r\n"));
  i.Close();
  quit(all ? 0 : 1);                      // as in build.py: 0 when B, with the stand-ins, is the original
}

function clock() {
  var sh = new ActiveXObject("WScript.Shell"), info = {}, rows = lines(HERE + "info.txt"), i, order, was = new Date().getTime(), mark = was, spent = 0, f;
  for (i = 0; i < rows.length; i++) info[rows[i][0]] = rows[i][1];
  order = sh.RegRead("HKCU\\Control Panel\\International\\iDate");      // only read: the order in which the date command wants the day
  if (order != "0" && order != "1" && order != "2") stop("this PC's date format is not known, so the clock stays as it is");
  function two(n) { return (n < 10 ? "0" : "") + n; }
  function put(ms) {
    var t = new Date(ms), y = t.getFullYear(), m = two(t.getMonth() + 1), d = two(t.getDate()), near;
    sh.Run("cmd /c date " + (order == "0" ? m + "-" + d + "-" + y : order == "1" ? d + "-" + m + "-" + y : y + "-" + m + "-" + d) +
      "& time " + two(t.getHours()) + ":" + two(t.getMinutes()) + ":" + two(t.getSeconds()), 0, true);
    near = new Date().getTime() - ms;
    return near > -2000 && near < 30000;
  }
  function set(ms) {
    spent += new Date().getTime() - mark;
    if (!put(ms)) { mark = new Date().getTime(); throw new Error("the clock could not be set (it needs an administrator)"); }
    mark = ms;
  }
  function timed(what, command, made, pe, want) {
    var ms = want * 1000, k, got, t;
    for (k = 1; k <= 8; k++) {
      set(ms);
      i = sh.Run("cmd /c " + command + " >> clock.log 2>&1", 0, true);
      if (i || !fs.FileExists(made)) throw new Error(what + " failed, exit status " + i);
      t = read(made);
      got = number(t, pe ? number(t, 60) + 8 : 4);
      WScript.Echo(what + ": exit status 0, time stamp " + got + (got == want ? ", as wanted" : ", wanted " + want) + " (try " + k + ")");
      if (got == want) return;
      ms += (want - got) * 1000;
    }
    throw new Error(what + " never got the time stamp");
  }
  if (!fs.FileExists(WORK + "link\\frogger.exe") || !fs.FileExists(WORK + "link_standins\\frogger.exe")) stop("run RUN.BAT first");
  done("CLOCK_WAS.TXT", "The clock was changed at " + new Date(was) + ". If it was not set back, set it by hand.");
  CHANGED = true;
  try {
    var dirs = ["clock_a", "clock_b"];
    for (var k = 0; k < 2; k++) {
      sh.CurrentDirectory = WORK + dirs[k];
      timed("CVTRES for " + "AB".charAt(k), info.cvtres, WORK + dirs[k] + "\\frogrsrc.obj", false, parseInt(info.res_stamp, 10));
      timed("LINK for " + "AB".charAt(k), "LINK.EXE @link2.rsp", WORK + dirs[k] + "\\frogger.exe", true, parseInt(info.link_stamp, 10));
    }
    f = "";
  } catch (e) {
    f = e.message;
  }
  spent += new Date().getTime() - mark;
  CHANGED = false;
  WScript.Echo(put(was + spent) ? "The clock is set back (to within a few seconds): " + new Date() : "THE CLOCK COULD NOT BE SET BACK. SET IT BY HAND. It was " + new Date(was) + " when this started");
  if (f) stop(f);
  done("clock_done.txt", "both links");
}

try {
  var what = WScript.Arguments.length ? WScript.Arguments(0) : "", more = WScript.Arguments.length > 1 ? WScript.Arguments(1) : "";
  learn();
  if (what == "check" && (more === "" || more == "any-dll")) check(more == "any-dll");
  else if (what == "join" && (more == "a" || more == "b")) join(more);
  else if (what == "report") report(more == "clock");
  else if (what == "clock") clock();
  else stop("not a command: RUN.BAT starts this script");
} catch (e) {
  if (ENDING !== null) WScript.Quit(ENDING);
  WScript.Echo("STOPPED by an error: " + e.message + " (" + e.number + ")");
  WScript.Quit(2);
}
