*IMPORTANT STEP TO FOLLOW*
Gmail blocks direct SMTP from ESP8266 unless you configure authentication correctly. You have to follow this setups:

Option 1: App Password

Requirements: Google account with 2-Step Verification enabled

Steps:

Go to Google Account → Security
Turn on 2-Step Verification
Go to App Passwords
Select:
App: Mail
Device: Other (enter ESP8266)
Generate password
Use this 16-character password in your ESP8266 code instead of your Gmail password

SMTP settings:

Server: smtp.gmail.com
Port: 465 (SSL) or 587 (TLS)
Email: your Gmail address
Password: App Password(that uve created not your gmail's password)

What you actually did:

ESP8266 connects to Gmail’s SMTP server (smtp.gmail.com)
Authenticates using your email + App Password
Sends an email using the SMTP protocol

Why App Password exists:

Google blocks direct login from devices like ESP8266
App Password is a restricted credential for SMTP/IMAP access
It bypasses full account access while still allowing email sending
