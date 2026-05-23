# CVTree Scale

CVTree stands for `Composition Vector Tree` which is the implementation
of an alignment-free algorithm to generate a dissimilarity matrix from
comparatively large collection of DNA or Amino Acid sequences,
preferably whole-genome data, for phylogenetic studies. CVTree Scale is a new version of CVTree, which is optimized for large scale data. A new data structure is used to store the composition vectors aligned in Kstr dimension.

## Main Programs

- cvtreeScl: the main program, it get the phylogenetic tree from the fasta files of genomes.
- g2cva: Get the composition vectors based on the fasta files of genomes.
- cva2dm: Get the distance matrix based on the compostion vectors
- cvxdump: Show composition vector
- extOneCV: Extend one composition vector from the aligned composition vectors.

## Installation

### Compile with CMake

#### Preparation

- cmake >= 3.1
- g++ >= 8.5 or other compiler supporting C++17 standard
- require ligrary: libz argparse nlohmann_json
- compiler with support openmp for parallel (_option_)
- Library (_option_): netcdf libhdf5 for c++

#### Compiling

1. unzip the package file and change into it
2. mkdir build and change into it
3. cmake .. or add some options you wanted
4. make
5. make install (_option_)

### Run Programs in Singularity

1. Install singularity. Please refer to the [official website of singularity](https://singularity.readthedocs.io/en/latest/index.html) for more detail.
   [singularity](https://singularity.readthedocs.io/en/latest/index.html)
2. run cvtree program by: `singularity run script/cvtree.sif cvtreeScl -G faa`
3. you can also build cvtree.sif by yourself (script/cvtree.def):
   `singularity build --fakeroot cvtree.sif cvtree.def`

## Run Programs with Example

If this is the first time you use CVTree package, please go to the
"example" folder. Edit "list" to include the genome names, and run
the cvtree command to get the phylogeny tree by:

    ../build/bin/cvtreeScl -G faa

More detail of the command usage can be obtaion by `-h` option.

## Reference

- Guanghong Zuo (2021) CVTree: A Parallel Alignment-free Phylogeny
  and Taxonomy Tool based on Composition Vectors of Genomes,
  BioRxiv doi:10.1101/2021.02.04.429726
- Ji Qi, Bin Wang, Bailin Hao (2004) Whole proteome prokaryote phylogeny
  without sequence alignment: a K-string composition approach, J Mol
  Evol, 58: 1–11
