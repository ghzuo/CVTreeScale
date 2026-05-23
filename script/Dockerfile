###
# Copyright (c) 2020  T-Life Research Center, Fudan University, Shanghai, China.
# See the accompanying Manual for the contributors and the way to cite this work.
# Comments and suggestions welcome. Please contact
# Dr. Guanghong Zuo <ghzuo@fudan.edu.cn>
# 
# @Author: Dr. Guanghong Zuo
# @Date: 2020-10-12 14:35:55
# @Last Modified By: Dr. Guanghong Zuo
# @Last Modified Time: 2026-05-23 Saturday 16:01:50
###

## Stage for build cvtree
FROM alpine AS dev
LABEL Version=0.2 \
  MAINTAINER="Guanghong Zuo<ghzuo@ucas.ac.cn>"\
  description="Docker image for CVTree Scale" 

## for develop environment
RUN apk --update add --no-cache g++ make cmake zlib-dev boost-dev
RUN apk --update add --no-cache hdf5-dev nlohmann-json
## Build cvtree
WORKDIR /root
COPY ./src /root/cvtree
RUN mkdir /root/cvtree/build/ && cd /root/cvtree/build/ && cmake .. && make 

## Stage for run cvtree 
FROM alpine AS run
COPY --from=dev /root/cvtree/build/bin/* /usr/local/bin/
RUN apk --update add --no-cache libgomp libstdc++ hdf5 hdf5-cpp

## for workplace
WORKDIR /root/data
#ENTRYPOINT ["cvtree"]
