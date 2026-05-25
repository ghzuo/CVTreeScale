/*
 * Copyright (c) 2022  Wenzhou Institute, University of Chinese Academy of
 * Sciences. See the accompanying Manual for the contributors and the way to
 * cite this work. Comments and suggestions welcome. Please contact Dr.
 * Guanghong Zuo <ghzuo@ucas.ac.cn>
 *
 * @Author: Dr. Guanghong Zuo
 * @Date: 2022-03-16 12:10:27
 * @Last Modified By: Dr. Guanghong Zuo
 * @Last Modified Time: 2026-05-25 Monday 13:00:49
 */

#include "cvtreescale.h"

int main(int argc, char *argv[]) {
  // get the input arguments
  Args myargs(argc, argv);

  // initial the distance matrix
  Mdist dm;
  dm.init(CVGinfo2Gname(myargs.glist));

  // assign the dm by reference DMs
  dm.assign(myargs.refdb);
  theInfo(dm.info());

  // init the distance matrix by species list
  if (dm.hasNAN()) {
    vector<CVArrayRead *> cvalist;
    if (!myargs.refdb.empty()) {
      vector<string> reflist;
      separateWord(reflist, myargs.refdb);
      for (auto nm : reflist) {
        auto cva = new CVArrayRead(nm);
        if (cva->ndxtran(myargs.glist) > 0) {
          cvalist.emplace_back(cva);
          theInfo("There are " + to_string(cva->nHit) + " CVs were used in " +
                  nm);
        } else {
          theInfo("No CVs find in " + nm);
          delete cva;
        }
      }
    }

    // obtain cv cache for missing cv
    if (hasNAN(myargs.glist)) {
      theInfo("There are " + to_string(nMissing(myargs.glist)) +
              " CVs missing");

      // get the cv array for the missing genomes
      auto cvaw = new CVArrayWrite(myargs.cvaName);
      cvaw->fillCV(myargs.cmeth, myargs.flist, myargs.glist, myargs.k);
      cvaw->writecva();
      delete cvaw;
      theInfo("Obtained all missing CVs");

      // add new cv array into list
      auto cvar = new CVArrayRead(myargs.cvaName);
      cvar->ndxtran(myargs.glist);
      cvar->getIntroDist(myargs.dmeth, dm);
      theInfo("Obtained the intro-distance for missing CVs");

      // for inter block distance if has reference database
      if (!cvalist.empty()) {
        cvalist.emplace_back(cvar);
      } else {
        delete cvar;
      }
    } else {
      theInfo("Obtained all distance from reference databases");
    }

    // get the inter distance
    if (cvalist.size() > 1) {
      for (auto ita = cvalist.begin(); ita != cvalist.end(); ++ita) {
        for (auto itb = ita + 1; itb != cvalist.end(); ++itb) {
          (*ita)->getInterDist(myargs.dmeth, **itb, dm);
        }
      }
      theInfo("Obtained the inter-distance between CV arrays");
    }
  }

  // output the distance matrix
  dm.writemtx(myargs.dmName);
  theInfo("Obtain all distance");

  // output the Tree
  Node *aTree = Node::initial();
  myargs.tmeth->tree(aTree, dm);
  aTree->outnwk(myargs.treeName);
  theInfo("Obtain phylogenetic tree");
}

/*********************************************************************/
/******************** End of Main programin **************************/
/*********************************************************************/

Args::Args(int argc, char **argv)
    : cvaName(""), treeName(""), dmName(""), k(6), nboot(0) {

  program = argv[0];
  memorySize = getMemorySize() * 0.8;

  string pdir("cvtree/");
  string listfile("list");
  string methStr("Hao");
  string gtype("faa");
  string gdir("");
  string cvdir(pdir + "cv/");
  string listkval("5 6 7");
  bool refself(false);
  string btdir("resample/");
  int nBoot(0);

  char ch;
  while ((ch = getopt(argc, argv, "i:G:V:P:k:d:t:m:M:r:g:S:b:Rqh")) != -1) {
    switch (ch) {
    case 'i':
      listfile = optarg;
      break;
    case 'V':
      cvdir = optarg;
      if (!cvdir.empty())
        addsuffix(cvdir, '/');
      break;
    case 'G':
      gdir = optarg;
      addsuffix(gdir, '/');
      break;
    case 'P':
      pdir = optarg;
      addsuffix(pdir, '/');
      break;
    case 'r':
      refdb = optarg;
      break;
    case 'R':
      refself = true;
      break;
    case 'M':
      str2number(optarg, memorySize);
      memorySize *= 1073741824;
      break;
    case 'm':
      methStr = optarg;
      break;
    case 'k':
      listkval = optarg;
      break;
    case 'd':
      dmName = optarg;
      break;
    case 't':
      treeName = optarg;
      break;
    case 'q':
      theInfo.quiet = true;
      break;
    case 'g':
      gtype = optarg;
      break;
    case 'S':
      btdir = optarg;
      addsuffix(btdir, '/');
      break;
    case 'b':
      nBoot = str2int(optarg);
      break;
    case 'h':
      usage();
    case '?':
      usage();
    }
  }

  // check the genome type
  if (gtype != "faa" && gtype != "ffn" && gtype != "fna") {
    cerr << "Only faa/ffn/fna are supported!\n" << endl;
    exit(1);
  }

  // set the method
  if (methStr == "Hao" || methStr == "CVTree") {
    cmeth = CVmeth::create("Hao", cvdir, gtype);
    dmeth = DistMeth4CVA::create("Cosine");
    tmeth = TreeMeth::create("NJ");
  } else if (methStr == "InterSet") {
    cmeth = CVmeth::create("Count", cvdir, gtype);
    dmeth = DistMeth4CVA::create("InterSet");
    tmeth = TreeMeth::create("NJ");
  } else if (methStr == "InterList") {
    cmeth = CVmeth::create("Count", cvdir, gtype);
    dmeth = DistMeth4CVA::create("InterList");
    tmeth = TreeMeth::create("NJ");
  } else {
    vector<string> mlist;
    separateWord(mlist, methStr, ":");
    if (mlist.size() > 1) {
      cmeth = CVmeth::create(mlist[0], cvdir, gtype);
      dmeth = DistMeth4CVA::create(mlist[1]);
      if (mlist.size() > 2) {
        tmeth = TreeMeth::create(mlist[2]);
      } else {
        tmeth = TreeMeth::create("NJ");
      }
    } else {
      cerr << "Unknow Method: " << methStr << endl;
      exit(3);
    }
  }

  // read the genome list
  map<string, string> nameMap;
  readNameMap(listfile, flist, nameMap);
  uniqueWithOrder(flist);

  // get the glist by flist and nameMap
  unsigned ndx(0);
  for (auto &fname : flist) {
    auto iter = nameMap.find(fname);

    // delete the suffix of file
    if (getsuffix(fname) == gtype)
      fname = delsuffix(fname);

    // get the CV info
    if (iter != nameMap.end()) {
      glist.emplace_back(iter->second, ndx++);
    } else {
      glist.emplace_back(getFileName(fname), ndx++);
    }
  }

  // set the outfile name
  if (cvaName.empty()) {
    cvaName = pdir + "/cvdb/" + cmeth->cvsuff.substr(1) + to_string(k);
    if (hasSuffix(cvaName, ".gz")) {
      cvaName = delsuffix(cvaName);
    }
  }

  // set the output dm name format
  if (dmName.empty()) {
#ifdef _NETCDF
    dmName = cvaName + "." + dmeth->name + ".nc";
#elif _HDF5
    dmName = cvaName + "." + dmeth->name + ".h5";
#else
    dmName = cvaName + "." + dmeth->name + ".txt";
#endif
  }

  // refer self distance matrix
  if (refself) {
    if (refdb.empty()) {
      refdb = dmName;
    } else {
      refdb += "," + dmName;
    }
  }

  // set the output tree name format
  if (treeName.empty()) {
    treeName = pdir + "tree/" + cmeth->cvsuff.substr(1) + to_string(k) + "." +
               dmeth->name + "." + tmeth->name + ".nwk";
  }
}

void Args::usage() {
  cerr << "\nThe total physical memory of this computer is " << memorySize
       << " Byte\n"
       << "\nProgram Usage: \n\n"
       << program << "\n"
       << " [ -d <dm> ]      Output distance matrix name, default: "
          "<Method>.<gtype>.<Suffix><K>\n"
       << " [ -t <nwk> ]     Output newick file name, default: "
          "<Method>.<gtype>.<Suffix><K>.nwk\n"
       << " [ -G <gdir> ]    Super directory of Input genome file, default: "
          "<current directory> \n"
       << " [ -g faa ]       Type of genome file [faa/ffn/fna], "
          "default: faa\n"
       << " [ -V <cvdir> ]   Super directory of cv files\n"
       << " [ -i list ]      Genome list for calculating, default: list\n"
       << " [ -k '5 6 7' ]   Values of k, default: K = 5 6 7\n"
       << " [ -r <matrix> ]  Reference distance matrices, split with ','\n"
       << " [ -R ]           Refer the output distance matrix\n"
       << " [ -M <N> ]       Running memory size as G roughly,\n"
       << "                  default 80% of physical memory\n"
       << " [ -m Hao ]       Select CVTree Method from Hao/InterList/InterSet, "
          "default: Hao\n"
       << " [ -S resample/ ]  cache folder for resample, default: resample/\n"
       << " [ -b <n> ]        bootstrap times, default: no bootstrape\n"
       << " [ -q ]           Run command in quiet mode\n"
       << " [ -h ]           Display this information\n"
       << endl;
  exit(1);
}
