/*
 * Copyright (c) 2022  Wenzhou Institute, University of Chinese Academy of
 * Sciences. See the accompanying Manual for the contributors and the way to
 * cite this work. Comments and suggestions welcome. Please contact Dr.
 * Guanghong Zuo <ghzuo@ucas.ac.cn>
 *
 * @Author: Dr. Guanghong Zuo
 * @Date: 2022-03-16 12:10:27
 * @Last Modified By: Dr. Guanghong Zuo
 * @Last Modified Time: 2023-01-16 10:39:37
 */

#include "cvarray.h"
#include "cvcache.h"
#include "kstring.h"
#include "readgenome.h"
#include "stringOpt.h"

void usage(const string &);
void cvdump(const string &);
void cvadump(const string &);
void cvcdump(const string &);
void ndxdump(const string &);

int main(int argc, char *argv[]) {

  string gtype = "faa";
  string infile;
  string program = argv[0];
  string ftype("");
  bool kstr = true;

  char ch;
  while ((ch = getopt(argc, argv, "t:i:g:nh")) != -1) {
    switch (ch) {
    case 't':
      ftype = optarg;
      break;
    case 'i':
      infile = optarg;
      break;
    case 'g':
      gtype = optarg;
      break;
    case 'n':
      kstr = false;
      break;
    case 'h':
      usage(program);
    case '?':
      usage(program);
    }
  }

  // get gene type to read and read gene file
  GeneType mygene(gtype);
  Kstr::init(mygene.letters);

  // get file type
  if (ftype.empty()) {
    ftype = getsuffix(infile);
  }

  if (ftype.compare("cva") == 0) {
    cvadump(infile);
  } else if (ftype.compare("cvc") == 0) {
    cvcdump(infile);
  } else if (ftype.compare("ndx") == 0) {
    ndxdump(infile);
  } else {
    cvdump(infile);
  }
}

void usage(const string &program) {
  cerr << "\nProgram Usage: \n\n"
       << program << "\n"
       << "  -i <cvfile>        input file name\n"
       << " [ -g faa ]          type of genome file, default: faa\n"
       << " [ -t <filetype> ]   type of file: cv, cva, cvc, ndx, default: cv\n"
       << " [ -n ]              output the number code, default: the letters\n"
       << " [ -h ]              Display this information\n"
       << endl;
  exit(1);
}

void cvdump(const string &infile) {
  CVvec cv;
  cout << "The inner of CV: " << readcv(infile, cv) << endl;
  cout << "The size  of CV: " << cv.size() << endl;

  for (const auto &cd : cv)
    cout << cd.first << "\t" << cd.second << endl;
};

void cvadump(const string &infile) {
  ifstream ifb(infile);
  vector<CVatom> list;
  char buf[8];
  while (ifb.read(buf, sizeof(buf))) {
    if (*reinterpret_cast<int64_t *>(buf) == -1) {
      ifb.read(buf, sizeof(buf));
      cout << "The K is: " << *reinterpret_cast<Kstr *>(buf) << endl;
      for (auto it : list)
        cout << it.index << "\t" << it.value << endl;
      list.clear();
    } else {
      list.emplace_back(*reinterpret_cast<CVatom *>(buf));
    }
  }
  ifb.close();
}

void cvcdump(const string &infile) {
  ifstream fcv(infile.c_str());
  CVbrick cb;
  while (fcv.read(reinterpret_cast<char *>(&cb), sizeof(cb))) {
    cout << cb << endl;
  }
  fcv.close();
}

void ndxdump(const string &infile) {
  ifstream fks(infile.c_str());
  pair<Kstr, size_t> kdx;
  cout << "Kstr"
       << "\t"
       << "length" << endl;
  while (fks.read(reinterpret_cast<char *>(&kdx), sizeof(kdx))) {
    cout << kdx.first << "\t" << kdx.second << endl;
  }
  fks.close();
}