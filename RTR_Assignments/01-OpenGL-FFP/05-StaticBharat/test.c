void orange(GLfloat x, GLfloat y, GLfloat z)
{
    glColor3f(1.0f, 0.5f, 0.0f);
    glVertex3f(x, y, z);
}

void white(GLfloat x, GLfloat y, GLfloat z)
{
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(x, y, z);
}

void green(GLfloat x, GLfloat y, GLfloat z)
{
    glColor3f(0.2f, 0.8f, 0.2f);
    glVertex3f(x, y, z);
}

void DrawB()
{
    glPushMatrix();
    glTranslatef(posB, 0.0f, 0.0f);

    // outerLine
    glBegin(GL_POLYGON);

    green(-0.4,-0.6,0.0);
    green(-0.2,-0.6,0.0);
    green(0.2,-0.6,0.0);
    green(0.4,-0.4,0.0);
    white(0.4,-0.2,0.0);
    white(0.2,0.0,0.0);
    white(0.4,0.2,0.0);
    orange(0.4,0.4,0.0);
    orange(0.2,0.6,0.0);
    orange(-0.4,0.6,0.0);
    orange(-0.4,0.0,0.0);
    green(-0.4,-0.6,0.0);

    glEnd();

    // InnerPart 1
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,0.4);
    glVertex2f(-0.2,0.2);
    glVertex2f(0.1,0.2);
    glVertex2f(0.2,0.25);
    glVertex2f(0.2,0.35);
    glVertex2f(0.1,0.4);

    glEnd();

    // InnerPart 2
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,-0.2);
    glVertex2f(-0.2,-0.4);
    glVertex2f(0.1,-0.4);
    glVertex2f(0.2,-0.35);
    glVertex2f(0.2,-0.25);
    glVertex2f(0.1,-0.2);

    glEnd();

    glPopMatrix();
}

void DrawH()
{
    glPushMatrix();
    glTranslatef(posH, 0.0f, 0.0f);

    // LeftPart
    glBegin(GL_POLYGON);

    orange(-0.4,0.6,0.0);
    orange(-0.2,0.6,0.0);
    white(-0.2,0.0,0.0);
    green(-0.2,-0.6,0.0);
    green(-0.4,-0.6,0.0);
    white(-0.4,0.0,0.0);

    glEnd();

    // RightPart
    glBegin(GL_POLYGON);

    orange(0.2,0.6,0.0);
    orange(0.4,0.6,0.0);
    white(0.4,0.0,0.0);
    green(0.4,-0.6,0.0);
    green(0.2,-0.6,0.0);
    white(0.2,0.0,0.0);

    glEnd();

    // MiddleBar
    glColor3f(1,1,1);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,0.1);
    glVertex2f(0.2,0.1);
    glVertex2f(0.2,-0.1);
    glVertex2f(-0.2,-0.1);

    glEnd();

    glPopMatrix();
}

void DrawA()
{
    glPushMatrix();
    glTranslatef(posA, 0.0f, 0.0f);

    // outerLine
    glBegin(GL_POLYGON);

    green(-0.6,-0.6,0.0);
    green(-0.3,-0.6,0.0);
    white(-0.2,-0.2,0.0);
    white(0.2,-0.2,0.0);
    green(0.3,-0.6,0.0);
    green(0.6,-0.6,0.0);
    orange(0.2,0.6,0.0);
    orange(-0.2,0.6,0.0);
    green(-0.6,-0.6,0.0);

    glEnd();

    // InnerPart - Triangle
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(0.0,0.4);
    glVertex2f(-0.1,0.1);
    glVertex2f(0.1,0.1);

    glEnd();

    // InnerPart - Down
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,-0.2);
    glVertex2f(-0.3,-0.6);
    glVertex2f(0.3,-0.6);
    glVertex2f(0.2,-0.2);

    glEnd();

    glPopMatrix();
}

void DrawR()
{
    glPushMatrix();
    glTranslatef(posR, 0.0f, 0.0f);

    // outerLine
    glBegin(GL_POLYGON);

    orange(-0.4,0.6,0.0);
    orange(0.2,0.6,0.0);
    orange(0.4,0.4,0.0);
    white(0.4,0.2,0.0);
    white(0.2,0.0,0.0);

    green(0.5,-0.6,0.0);
    green(0.3,-0.6,0.0);
    white(0.05,-0.15,0.0);
    white(-0.2,-0.15,0.0);

    green(-0.2,-0.6,0.0);
    green(-0.4,-0.6,0.0);
    white(-0.4,0.0,0.0);

    glEnd();

    // InnerPart
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,0.4);
    glVertex2f(-0.2,0.2);
    glVertex2f(0.1,0.2);
    glVertex2f(0.2,0.25);
    glVertex2f(0.2,0.35);
    glVertex2f(0.1,0.4);

    glEnd();

    glPopMatrix();
}

void DrawA2()
{
    glPushMatrix();
    glTranslatef(posA2, 0.0f, 0.0f);

    // outerLine
    glBegin(GL_POLYGON);

    green(-0.6,-0.6,0.0);
    green(-0.3,-0.6,0.0);
    white(-0.2,-0.2,0.0);
    white(0.2,-0.2,0.0);
    green(0.3,-0.6,0.0);
    green(0.6,-0.6,0.0);
    orange(0.2,0.6,0.0);
    orange(-0.2,0.6,0.0);
    green(-0.6,-0.6,0.0);

    glEnd();

    // InnerPart - Triangle
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(0.0,0.4);
    glVertex2f(-0.1,0.1);
    glVertex2f(0.1,0.1);

    glEnd();

    // InnerPart - Down
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,-0.2);
    glVertex2f(-0.3,-0.6);
    glVertex2f(0.3,-0.6);
    glVertex2f(0.2,-0.2);

    glEnd();

    glPopMatrix();
}

void DrawT()
{
    glPushMatrix();
    glTranslatef(posT, 0.0f, 0.0f);

    // TopPart - HorizontalBar
    glBegin(GL_POLYGON);

    orange(-0.4,0.6,0.0);
    orange(0.4,0.6,0.0);
    orange(0.4,0.4,0.0);
    orange(-0.4,0.4,0.0);

    glEnd();

    // MiddlePart - VerticalStem
    glBegin(GL_POLYGON);

    orange(-0.1,0.4,0.0);
    orange(0.1,0.4,0.0);
    white(0.1,0.0,0.0);
    green(0.1,-0.6,0.0);
    green(-0.1,-0.6,0.0);
    white(-0.1,0.0,0.0);

    glEnd();

    glPopMatrix();
}