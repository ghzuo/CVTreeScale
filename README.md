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

### Run Programs in Singularity/Docker

1. Install singularity. Please refer to the [official website of singularity](https://sylabs.io/docs/) for more detail.
2. run cvtreeScl program by: `singularity run script/cvtree.sif cvtreeScl -G faa`
3. You can also build cvtree.sif by yourself (script/cvtree.def):
   `singularity build --fakeroot cvtree.sif cvtree.def`
4. A Dockerfile is provided to build the docker image in the script folder, you can build it by:
   `docker build -t cvtree-scale . -f script/Dockerfile`

## Run Programs with Example

If this is the first time you use CVTree package, please go to the
"example" folder. Edit "list" to include the genome names, and run
the cvtree command to get the phylogeny tree by:

    ../build/bin/cvtreeScl -G faa

More detail of the command usage can be obtaion by `-h` option.

## Reference

- Guanghong Zuo (2026) CVTree Scale: The large-scale data edition of Composition Vector Tree. **In Preparation**
- Guanghong Zuo (2021) CVTree: A Parallel Alignment-free Phylogeny and Taxonomy Tool Based on Composition Vectors of Genomes. Genomics Proteomics & Bioinformatics, 19, 662-667.
