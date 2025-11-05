-- Catch the description about the crime. Since the stolen thing is known as cs50 duck, just set the 'duck' as a searching key word.
SELECT description FROM crime_scene_reports
WHERE year = 2024 AND month = 7 AND day = 28 AND street = 'Humphrey Street' AND description LIKE '%duck%';

-- In the selected description there are 3 witnesses, selecting get their information with 'bakery'.
SELECT transcript FROM interviews
WHERE year = 2024 AND month = 7 AND day = 28 AND transcript LIKE '%bakery%';

-- According to the first witness, check the parking lot within 10:15 - 10:25 to find the license plate of the car which was exiting.
-- T1 contains the license plate
CREATE TEMPORARY TABLE T1 AS
SELECT license_plate, minute FROM bakery_security_logs
WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25 AND activity = 'exit';
SELECT * FROM T1;

-- According to the second witness, check the ATM transactions to find who withdraw the money this day in Leggett Street by getting the bank account.
-- T2 contains the account number
CREATE TEMPORARY TABLE T2 AS
SELECT atm_transactions.account_number FROM atm_transactions JOIN bank_accounts ON atm_transactions.account_number = bank_accounts.account_number
WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw';
SELECT * FROM T2;

-- Combine T1 with T2, reducing the number of suspects to match more evidences.
-- T3 contains the name, passport number and phone number of suspects.
-- At this stage, 4 suspects remain.
CREATE TEMPORARY TABLE T3 AS
SELECT people.name, people.passport_number, people.phone_number FROM people
JOIN T1 ON T1.license_plate = people.license_plate
JOIN bank_accounts ON bank_accounts.person_id = people.id
JOIN T2 ON T2.account_number = bank_accounts.account_number;
SELECT * FROM T3;

-- Accoring to the third witness, the theif will take the earliest flight tomorrow. Use this condition to narrow down the options.
-- T4 adds flights information based on T3. (Unnecessary creating a new table but just to make sure everything goes well...)
-- At this stage, 3 suspects remain.
CREATE TEMPORARY TABLE T4 AS
SELECT T3.*, flights.id, flights.hour, flights.minute FROM flights
JOIN passengers ON passengers.flight_id = flights.id
JOIN T3 ON passengers.passport_number = T3.passport_number
JOIN airports ON flights.origin_airport_id = airports.id
WHERE year = 2024 AND month = 7 AND day = 29 AND airports.city = 'Fiftyville'
ORDER BY flights.hour, flights.minute;
SELECT * FROM T4;

-- Also accoring to the third witness, the theif made a call to the accomplice.
-- T5 can be used to match the accomplice!
-- At this stage, the theif is found.
CREATE TEMPORARY TABLE T5 AS
SELECT T4.name, T4.id, phone_calls.caller, phone_calls.receiver FROM phone_calls
JOIN T4 ON phone_calls.caller = T4.phone_number
WHERE year = 2024 AND month = 7 AND day = 28 AND duration < 60 AND T4.id = 36;
SELECT * FROM T5;

-- Get the accomplice.
SELECT people.*
FROM people
JOIN T5 ON T5.receiver = people.phone_number;

-- Get the destination.
SELECT city FROM airports
JOIN flights ON flights.destination_airport_id = airports.id
JOIN T5 ON T5.id = flights.id;

