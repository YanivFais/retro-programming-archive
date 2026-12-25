
package IGame.server3;

import java.net.*;
import java.io.*;

public class HelloThread extends Thread
{
  ServerSocket serverSocket = null;
  HelloThread() {
    GameServer.availablePort = new boolean[GameServer.maxConnections];
    for (int i=0;i<GameServer.maxConnections;i++)
      GameServer.availablePort[i] = true;
    try {
      serverSocket = new ServerSocket(GameServer.basePort -1);
      System.out.println("Hello1");
    }
    catch (IOException e) {
      System.out.println("Could not listen on port: " + 4444 + ", " + e);
      System.exit(1);
    }
  }

  public void run() {
    if (serverSocket == null)
      return;
    try {
      System.out.println("adress of the server: "+InetAddress.getLocalHost().toString());
    }
    catch (Exception e) {
      System.out.println("HelloThread:"+e);
      System.exit(1);
    }
    while (true) {
      System.out.println("HelloThread: Waiting for someone to talk to me:");
      Socket clientSocket = null;
      try {
        clientSocket = serverSocket.accept();
      }
      catch (IOException e) {
        System.out.println("Accept failed: " +e);
        System.exit(1);
      }
      try {
        System.out.println("HelloTherad:set up data streams");
        DataInputStream is = new DataInputStream(new BufferedInputStream(clientSocket.getInputStream()));
        PrintWriter os = new PrintWriter(clientSocket.getOutputStream());
        InputStreamReader isr = new InputStreamReader(is);
        BufferedReader br = new BufferedReader(isr);
        String inputLine,outputLine,name;
        if ((inputLine = br.readLine()) != null) {
          System.out.println("Hello Thread:Received:"+inputLine);
          outputLine = "";
          if (inputLine.startsWith("Hello")) {
            int portNumber = GameServer.getPortNumber();
            new SendThread(portNumber).start();
            outputLine = String.valueOf(portNumber);
            System.out.println("Assign " + clientSocket.getInetAddress().toString()+" to port"+outputLine);
          }
          os.println(outputLine);
          os.flush();
        }
        os.close();
        is.close();
        clientSocket.close();
      }
      catch (IOException e) {
        e.printStackTrace();
      }
      catch (Exception e) {
        System.out.println("HelloTherad:"+e);
      }
    }
  }

  protected void finalize() {
    if (serverSocket != null) {
      try {
        serverSocket.close();
      }
      catch (IOException e) {
        e.printStackTrace();
      }
      serverSocket = null;
    }
  }
}
