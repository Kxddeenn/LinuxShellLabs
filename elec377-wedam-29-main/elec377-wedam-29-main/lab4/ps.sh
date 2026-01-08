#!/bin/bash

# ELEC377 - Operating System
# Lab 4 - Shell Scripting, ps.sh
# Program Description:
# List running programs using /proc with selectable columns.
# Always prints the user and pid
# Can set optional flags like group, vsz, comm, command 
# Exacly one of comm or command can be specified


# PHASE 1 

# Initializing boolean values for each optional flag

showVSZ="no"
showComm="no"
showCommand="no"
showGroup="no"

#Checking -eo as first argument and shifting it out
if [[ "$1" != "-eo" ]]; then
    echo "-eo was not in the arguments"
    exit 1
fi 

shift

# Checking each argument in the input by shifting and checking flags
while [[ $# -gt 0 ]]; do
    
    if [[ $1 == "-vsz" ]]; then
        showVSZ="yes"
    
    elif [[ $1 == "-comm" ]]; then
        showComm="yes"
    
    elif [[ $1 == "-command" ]]; then
        showCommand="yes"

    elif [[ $1 == "-group" ]]; then
        showGroup="yes"
  
    else
        echo "Argument isn't valid"
        exit 1
   
    fi    
    shift
done

#Mutual exclusivity check on show command and show comm
if [[ "$showComm" == "yes" && "$showCommand" == "yes" ]]; then
    echo "Comm and command were both shown"
    exit 1
fi

# Printing out the variables
echo "showVSZ=$showVSZ"
echo "showComm=$showComm"
echo "showCommand=$showCommand"
echo "showGroup=$showGroup"

# Appending the mandatory two flags pid and user
columns="pid,user"

# Appending the optional flags
if [[ "$showGroup" == "yes" ]]; then
    columns="$columns,group"
fi

if [[ "$showVSZ" == "yes" ]]; then
    columns="$columns,vsz"
fi

if [[ "$showComm" == "yes" ]]; then
    columns="$columns,comm"
fi

if [[ "$showCommand" == "yes" ]]; then
    columns="$columns,command"
fi

# Running the command syntax
ps -eo $columns

# PHASE 2 

# Iterating through each process directory in /proc
for p in /proc/[0-9]*; do
# Checking if the path is a directory
    if [[ -d "$p" ]]; then
        echo "process dir is $p"
    fi
done

# PHASE 3A

#Selecting rows that start with "Fieldname:" and stripping labels and spaces to isolate target Field
pid=$(grep '^Pid:' $p/status | sed -e 's/^Pid:[[:space:]]*//')

comm=$(grep '^Name:' $p/status | sed -e 's/^Name:[[:space:]]*//')

uid=$(grep '^Uid:' $p/status | sed -e 's/^Uid:[[:space:]]*//' -e 's/[[:space:]].*//')

gid=$(grep '^Gid:' $p/status | sed -e 's/^Gid:[[:space:]]*//' -e 's/[[:space:]].*//')

vsz=$(grep '^VmSize:' $p/status | sed -e 's/^VmSize:[[:space:]]*//' -e 's/[[:space:]].*//')

#Replacing nulls with spaces
cmdline=$(tr '\0' ' ' < $p/cmdline)

#checking if cmdline is empty, and setting to value of comm if it is
#if it is a kernel process vsz will also be empty, so if it is empty set it to 0
if [ -z "$cmdline" ]; then
    cmdline="$comm"
    [ -z "$vsz" ] && vsz=0
fi

# Testing purposes
# cd /proc/1
# ls -1
# cat /proc/1/status
# grep '^VmSize:' /proc/1/status
# tr '\0' ' ' < /proc/1/cmdline

echo "$pid"
echo "$comm"
echo "$uid"
echo "$gid"
echo "$vsz"

# PHASE 3B

#using grep to filter on uid/gid so that the corresponding user/group name can be extracted using cut
userName=$(grep -E "^[^:]*:[^:]*:${uid}:" /etc/passwd | cut -d: -f1)
groupName=$(grep -E "^[^:]*:[^:]*:${gid}:" /etc/group | cut -d: -f1)

# root:x:0:0:root:/root:/bin/bash
# username, pass, uid, gid, info, home, shell

# root:x:0:
# user, pass, gid

echo "$userName"
echo "$groupName"

#cd /etc
# cat /etc/passwd
# cat /etc/group

# PHASE 4

#creating tmpfile
tmpfile="/tmp/tmpPs$$.txt"
> "$tmpfile"

# Iterating through each process directory in /proc

for p in /proc/[0-9]*; do
    if [[ -d "$p" ]]; then
        
        #PHASE 3A

        #Selecting rows that start with "Fieldname:" and stripping labels and spaces to isolate target Field

        pid=$(grep '^Pid:' $p/status | sed -e 's/^Pid:[[:space:]]*//')
        comm=$(grep '^Name:' $p/status | sed -e 's/^Name:[[:space:]]*//')
        uid=$(grep '^Uid:' $p/status | sed -e 's/^Uid:[[:space:]]*//' -e 's/[[:space:]].*//')
        gid=$(grep '^Gid:' $p/status | sed -e 's/^Gid:[[:space:]]*//' -e 's/[[:space:]].*//')
        vsz=$(grep '^VmSize:' $p/status | sed -e 's/^VmSize:[[:space:]]*//' -e 's/[[:space:]].*//')

        #Replacing nulls with spaces
        cmdline=$(tr '\0' ' ' < $p/cmdline)

        
        #checking if cmdline is empty, and setting to value of comm if it is
        #if it is a kernel process vsz will also be empty, so if it is empty set it to 0
        if [ -z "$cmdline" ]; then
            cmdline="$comm"
            [ -z "$vsz" ] && vsz=0
        fi

        #PHASE 3B

        #using grep to filter on uid/gid so that the corresponding user/group name can be extracted using cut
        userName=$(grep -E "^[^:]*:[^:]*:${uid}:" /etc/passwd | cut -d: -f1)
        groupName=$(grep -E "^[^:]*:[^:]*:${gid}:" /etc/group | cut -d: -f1)

        #Formatting and printing the fields for each process to tmpfile
        printf "%-8s %-20s %-12s %-12s %-10s\n" \
            "$pid" "$comm" "$userName" "$groupName" "$vsz" >> "$tmpfile"

    fi
done


# PHASE 5

# Printing the required header

printf "%-8s %-20s %-12s %-12s %-10s\n" \
    "PID" "COMMAND" "USER" "GROUP" "VSZ"

sort -n "$tmpfile"

rm -f "$tmpfile"
