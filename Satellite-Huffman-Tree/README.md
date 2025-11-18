
//SatelliteNode newNode -

creates a satellite node with given frequency andname
initializes left and right children to NULL

//freeTree -

recursively deletes all nodes in the tree

//createMinHeap - 

allocates empty min-heap

//minHeapify -

sorts by frequency then by name all the nodes/satellites

//extractMin -

removes and returns the smallest node

//insertMinHeap -

adds node while preserving heap order

//getHeight -

returns tree length/height

//printLevel

Prints nodes at a specific level

//printLevelOrder -

prints tree level by level

Cerinta 1  -> buildSatelliteTree -

uses createAndBuildMinHeap and insertMinHeap to build huffman tree from input data

Cerinta 2 -> decodeMessage -

converts binary path to satellite names and tranverses tree ( 0=left and 1 = right)

Cerinta 3 -> findPathToSatellite -

finds binary path to a satellite , returns true if found and stores path

Cerinta 4 -> findNodeByName -

searches tree for a satellite by name

findLCA -

finds lowest common ancestor of two satellites

isInputNode -

checks if LCA is in the query list

Main functions 

//cerinta1

input: reads satellite frequencies/names

action: calls buildSatelliteTree() → printLevelOrder()

output: tree structure

//cerinta2 

input: reads binary paths

action: Uses decodeMessage() to translate paths

output: decoded satellite names

//cerinta3 - 

input: reads satellite names

action: calls findPathToSatellite() for each satellite

output: binary paths

//cerinta4 -

input: reads query satellites

action: Uses findLCA() and checks isInputNode()

output: LCA name / all leaves


// main

checks arguments and runs the code for each corresponding task