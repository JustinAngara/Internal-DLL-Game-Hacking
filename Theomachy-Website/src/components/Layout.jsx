import { Outlet } from 'react-router-dom';
import styled from 'styled-components';
import Header from './Header.jsx';
import Footer from './Footer.jsx';

const Shell = styled.div`
  display: flex;
  flex-direction: column;
  min-height: 100vh;
`;

const Skip = styled.a`
  position: absolute;
  left: -9999px;
  top: var(--sp-2);
  z-index: 100;
  background: var(--bronze);
  color: var(--ink);
  padding: var(--sp-2) var(--sp-4);
  border-radius: var(--radius);
  font-family: var(--font-mono);
  font-size: var(--text-sm);

  &:focus {
    left: var(--sp-4);
  }
`;

const Main = styled.main`
  flex: 1 0 auto;
  width: 100%;
  max-width: var(--container);
  margin-inline: auto;
  padding-inline: var(--gutter);
  padding-block: var(--sp-8) var(--sp-9);
`;

const Layout = () => (
  <Shell>
    <Skip href="#main">Skip to content</Skip>
    <Header />
    <Main id="main">
      <Outlet />
    </Main>
    <Footer />
  </Shell>
);

export default Layout;
