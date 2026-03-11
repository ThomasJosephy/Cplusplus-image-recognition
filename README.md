# OS Project 1 - Image Search

A C/C++ image similarity search system utilizing multi-processing and Bash scripts.

## Components
* **img-search**: Core program that distributes the search workload across two child processes.
* **img-dist**: Provided tool for calculating the perceptive distance between two images.
* **launcher**: Execution script that temporarily manages environment variables.
* **list-file**: Utility script to list files within a specified directory.

## Usage
```bash
make
./launcher [-i|--interactive|-a|--automatic] image [database_path]
