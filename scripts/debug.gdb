# Stop at the actual C entry point and require a normal, zero-status exit.
set pagination off
set confirm off
set breakpoint pending off
break main
if $remote_session
  continue
else
  set disable-randomization off
  run
end
if $_hit_bpnum != 1
  thread apply all bt full
  quit 1
end
printf "Reached main with debug symbols\n"
bt
disable 1
continue
if $_isvoid($_exitcode)
  thread apply all bt full
  quit 1
end
if $_exitcode != 0
  quit 1
end
printf "GDB exit status 0\n"
quit 0
