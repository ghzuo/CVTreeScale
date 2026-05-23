# ~~~
# Copyright (c) 2026
# See the accompanying Manual for the contributors and the way to
# cite this work. Comments and suggestions welcome. Please contact
# Dr. Guanghong Zuo <ghzuo@ucas.ac.cn>
#
# @Author: Dr. Guanghong Zuo
# @Date: 2026-05-23 Saturday 11:01:30
# @Last Modified By: Dr. Guanghong Zuo
# @Last Modified Time: 2026-05-23 Saturday 14:51:05
# ~~~

include_directories("../kit")
link_libraries(libcvdm.a)
link_libraries(libkit.a)

set(CVDMHEADS
    readgenome.h
    kstring.h
    cvmeth.h
    cvbrick.h
    cvcache.h
    cvarray.h
    distmatrix.h
    distmeth4cva.h)
set(LIBCVDM_SRC
    ${CVDMHEADS}
    readgenome.cpp
    kstring.cpp
    cvbrick.cpp
    cvcache.cpp
    cvarray.cpp
    distmatrix.cpp
    distmeth4cva.cpp
    cvmeth.cpp)
add_library(cvdm STATIC ${LIBCVDM_SRC})

set(TREEHEADS tree.h treemeth.h marktree.h setsym.h)
set(LIBTREE_SRC ${TREEHEADS} tree.cpp treemeth.cpp marktree.cpp)
add_library(tree STATIC ${LIBTREE_SRC})

set(G2CVA_SRC ${CVDMHEADS} g2cva.h g2cva.cpp)
add_executable(g2cva ${G2CVA_SRC})
target_link_libraries(g2cva cvdm)

set(CVXDUMP_SRC ${CVDMHEADS} cvxdump.cpp)
add_executable(cvxdump ${CVXDUMP_SRC})
target_link_libraries(cvxdump cvdm)

set(EXTRACTONECV_SRC ${CVDMHEADS} extractOneCV.cpp)
add_executable(extOneCV ${EXTRACTONECV_SRC})
target_link_libraries(extOneCV cvdm)

set(CVDB2DM_SRC ${CVDMHEADS} cva2dm.h cva2dm.cpp)
add_executable(cva2dm ${CVDB2DM_SRC})
target_link_libraries(cva2dm cvdm)

set(CVTREESCALE_SRC ${CVDMHEADS} ${TREEHEADS} cvtreescale.h cvtreescale.cpp)
add_executable(cvtreeScl ${CVTREESCALE_SRC})
target_link_libraries(cvtreeScl cvdm tree)

install(TARGETS g2cva cvxdump extOneCV cva2dm cvtreeScl RUNTIME DESTINATION bin)
