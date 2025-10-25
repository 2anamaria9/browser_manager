//tema1

	Programul propus implementeaza un browser care gestioneaza mai multe tab-uri si pagini web. Utilizatorul poate deschide, inchide si naviga intre tab-uri, precum si sa acceseze pagini web, sa navigheze inapoi si inainte in istoric si sa vizualizeze istoricul de navigare.
	Pe langa structurile impuse de enunt, am ales sa ma folosesc de urmatoarele structuri:
	*l_node -> retine datele despre paginile salvate in cele doua stive, backward si forward
	*linked_list -> retine datele despre lista simplu inlantuita de pagini asociata celor doua stive, backward si forward
	*stack -> structura specifica de stiva, pentru cele doua stive, backward si forward
	*dll_node -> retine datele despre tab-urile din lista
	*tablist -> retine datele despre lista dublu inlantuita de tab-uri
	
	Utilizatorul dispune de o serie de comenzi cu ajutorul carora poate interactiona cu browser-ul si facilitatile sale. Fiecarei comenzi i se asociaza una sau mai multe functii.
	*comanda NEW_TAB are rolul de a crea un nou tab in browser, care va deveni tab-ul curent; fiecare tab este identificat printr-un id unic; totodata, noul tab este adaugat in lista dublu inlantuita de tab-uri;
	*comanda CLOSE inchide tab-ul curent; elimina tab-ul din lista dublu inlantuita de tab-uri si se elibereaza memoria ocupata de acesta; tab-ul anterior va deveni tab-ul curent
	*comanda OPEN <id> deschide tab-ul cu id-ul specificat; seteaza tab-ul specificat ca fiind tab-ul curent
	*comenzile NEXT si PREV permit navigarea la tab-ul anterior/urmator, care va deveni si cel curent; au la baza aceeasi functie a carei functionalitate difera prin prisma unei variabile de tip semnalizator; 
	*comanda PAGE <id> cauta in vectorul de pagini pagina cu id-ul specificat si o seteaza ca pagina curenta in tab-ul curent; se adauga fostul tab curent in stiva backward, iar stiva forward se goleste;
	*comanda BACKWARD navigheaza inapoi in istoricul tab-ului curent; pagina curenta se adauga in stiva forward,iar pagina anterioara acesteia devine cea curenta;
	*comanda FORWARD navigheaza inainte in istoricul tab-ului curent; pagina curenta se adauga in stiva backward,iar pagina urmatoare acesteia devine cea curenta;
	*comanda PRINT afiseaza id-urile tab-urilor din lista dublu inlantuita incepand cu cel curent, iar apoi descrierea paginii curente din acesta;
	*comanda PRINT_HISTORY <id> afiseaza istoricul de navigare pentru un tab-ul cu id-ul specificat, mai exact url-urile paginilor respective; se afiseaza mai intai continutul stivei forward in ordine inversa, cu ajutorul unei functii ajutatoare apelata recursiv, apoi continutul paginii curente si la final, cel al stivei backward.
	
	Pe langa functiile principale aferente comenzilor de mai sus, am mai adaugat *functii de creare a browser-ului,listei de tab-uri si a paginii default;
*functii de eliberare a memoriei pentru browser, tab-uri, stive si pagini;
*functia ajutatoare pentru afisarea inversa a stivei forward in cadrul comenzii PRINT_HISTORY <id>.
	Totodata, am avut in vedere efectuarea alocarilor si dealocarilor de memorie in mod corespunzator si verificarea oricaror erori generate de alocarea memoriei (am utilizat macro-ul DIE) sau de alte conditii invalide.
	
	
