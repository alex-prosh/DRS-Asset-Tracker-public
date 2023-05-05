import 'package:flutter/material.dart';

void main() => runApp(MyApp());

class MyApp extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'DRS Asset Tracking',
      theme: ThemeData(
        primarySwatch: Colors.blue,
      ),
      home: HomePage(),
      routes: {
        '/home': (context) => HomePage(),
        '/page1': (context) => Page1(),
        '/page2': (context) => Page2(),
        '/page3': (context) => Page3(),
        '/page4': (context) => Page4(),
      },
    );
  }
}

class HomePage extends StatefulWidget {
  @override
  _HomePageState createState() => _HomePageState();
}

class _HomePageState extends State<HomePage> {
  int _currentIndex = 0;

  void _onTabTapped(int index) {
    setState(() {
      _currentIndex = index;
    });
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      body: IndexedStack(
        index: _currentIndex,
        children: <Widget>[
          Page1(), // Page 1
          Page2(), // Page 2
          Page3(), // Page 3
          Page4(), // Page 4
        ],
      ),
      bottomNavigationBar: BottomNavigationBar(
        type: BottomNavigationBarType.fixed,
        currentIndex: _currentIndex,
        onTap: _onTabTapped,
        items: [
          BottomNavigationBarItem(
            icon: Icon(Icons.house),
            label: 'Home',
          ),
          BottomNavigationBarItem(
            icon: Icon(Icons.pageview),
            label: 'Assets',
          ),
          BottomNavigationBarItem(
            icon: Icon(Icons.notifications),
            label: 'Events Log',
          ),
          BottomNavigationBarItem(
            icon: Icon(Icons.map),
            label: 'Map',
          ),
        ],
      ),
    );
  }
}

// Placeholder pages for demonstration
class Page1 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - Home Page'),
        automaticallyImplyLeading: false,
      ),
      body: Center(
        child: Column(
            children: <Widget> [
              Container(
                margin: EdgeInsets.only(top:50),
                child:Text('Welcome to DRS Asset Tacking'),
              ),
            ]
          )
      ),
    );
  }
}

class Page2 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - Assets'),
        automaticallyImplyLeading: false,
      ),
      body: Center(
        child: Text('[Assets Table]'),
      ),
    );
  }
}

class Page3 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - Events Log'),
        automaticallyImplyLeading: false,
      ),
      body: Center(
        child: Text('[Events Log Table]')
      ),
    );
  }
}

class Page4 extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: Text('DRS Asset Tracking - Map'),
        automaticallyImplyLeading: false,
      ),
      body: Center(
        child: SingleChildScrollView(
          scrollDirection: Axis.vertical,
          child: Column(
            children: <Widget> [
              Container(
                child:Image.asset('assets/flr3.jpg'),
              ),
              Container(
                child:Image.asset('assets/flr3.jpg'),
              ),
              Container(
                child:Image.asset('assets/flr3.jpg'),
              )
            ]
          )
        )
      ),
    );
  }
}
