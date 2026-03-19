#!/usr/bin/env python3
import cgi
import subprocess
import os

print("Content-Type: text/html\n")

form = cgi.FieldStorage()
action = form.getvalue("action")

BASE_DIR = os.path.dirname(__file__)
APP = os.path.join(BASE_DIR, "student_app.exe")

print("<html><body>")
print("<h2>Student Management System</h2>")

try:
    if action == "display":
        output = subprocess.check_output([APP, "display"])

    elif action == "search":
        roll = form.getvalue("roll")
        output = subprocess.check_output([APP, "search", roll])

    elif action == "delete":
        roll = form.getvalue("roll")
        output = subprocess.check_output([APP, "delete", roll])

    elif action == "add":
        roll = form.getvalue("roll")
        name = form.getvalue("name")
        marks = form.getvalue("marks")
        output = subprocess.check_output([APP, "add", roll, name, marks])

    else:
        output = b"Invalid action"

    print("<pre>")
    print(output.decode())
    print("</pre>")

except Exception as e:
    print("<h3>Error occurred</h3>")
    print("<pre>")
    print(str(e))
    print("</pre>")

print("</body></html>")

