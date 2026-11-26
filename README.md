# JobTrack CLI  

A command-line job application tracker written in C.

## Features

- Add a job with a company, job title, and status
- View saved jobs
- Search jobs by company or job title
- Update a job’s status
- Save jobs between runs using `jobs.txt`

## Requirements

- macOS with the Clang C compiler

## Build and run

Open the project folder in Terminal and run:

```bash
clang main.c -o jobtrack
./jobtrack

```

## Menu options

1. Add a job
2. View saved jobs
3. Search jobs
4. Update a job status
5. Exit

## Data file

The program stores job entries in `jobs.txt`. The file is created when you add your first job.