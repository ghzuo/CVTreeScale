/*
 * Copyright (c) 2022  Wenzhou Institute, University of Chinese Academy of
 * Sciences. See the accompanying Manual for the contributors and the way to
 * cite this work. Comments and suggestions welcome. Please contact Dr.
 * Guanghong Zuo <ghzuo@ucas.ac.cn>
 *
 * @Author: Dr. Guanghong Zuo
 * @Date: 2022-03-16 12:10:27
 * @Last Modified By: Dr. Guanghong Zuo
 * @Last Modified Time: 2026-05-23 Saturday 09:48:44
 */

#ifndef CVTREESCALE_H
#define CVTREESCALE_H

#include "cvarray.h"
#include "cvmeth.h"
#include "marktree.h"
#include "treemeth.h"
#ifdef _OPENMP
#include <omp.h>
#endif

using namespace std;

// read arguments
struct Args {
  string program, cvaName, dmName, treeName;
  string refdb;
  size_t nboot;
  size_t k;
  vector<string> flist;
  vector<CVGinfo> glist;
  float memorySize;

  CVmeth *cmeth;
  DistMeth4CVA *dmeth;
  TreeMeth *tmeth;

  Args(int, char **);
  void usage();
};

#endif
